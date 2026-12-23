"""The bricks of tools/gen_architecture.py: a model's parts as small lists [kind, values], how groups of them are moved and
mirrored, and how they are written. A part's `y` is its foot for boxes and cylinders, its middle for everything else."""
import math

ORDER = ("len", "r", "r2", "rx", "ry", "rz", "w", "h", "d", "wid", "hgt", "shape", "round", "belly", "nose", "tail", "root", "tip", "sweep",
         "thick", "dihedral", "span", "pts", "n", "size", "taper", "seg", "x", "y", "z", "rot", "pitch", "roll", "glass", "surf", "color",
         "emit", "noise", "seed", "mirror", "group", "pivot", "spin")
LENGTHS = ("len", "r", "r2", "rx", "ry", "rz", "w", "h", "d", "wid", "hgt", "root", "tip", "sweep", "thick", "dihedral", "span", "size",
           "nose_", "x", "y", "z")
DEFAULT = {"x": 0, "y": 0, "z": 0, "rot": 0, "pitch": 0, "roll": 0, "taper": 0, "emit": 0}


def num(v):
    return ("%.2f" % v).rstrip("0").rstrip(".").replace("-0", "0", 1) if abs(v) < 0.005 else ("%.2f" % v).rstrip("0").rstrip(".")


def text(p):
    kind, kv = p
    out = []
    for k in ORDER:
        if k not in kv or kv[k] is None: continue
        v = kv[k]
        if k in DEFAULT and not isinstance(v, str) and abs(v - DEFAULT[k]) < 0.005: continue
        out.append('%s="%s"' % (k, v) if k == "pts" else "%s=%s" % (k, v if isinstance(v, str) else num(v)))
    return kind + " " + " ".join(out)


# ---------------------------------------------------------------------------------------------------- the bricks
def _p(kind, x, y, z, c, e, kw, **own):
    kv = dict(own, x=x, y=y, z=z, color=c, emit=e)
    for a, b in (("m", "mirror"), ("g", "group"), ("s", "surf")):
        if a in kw: kv[b] = kw.pop(a)
    kv.update(kw)
    return [kind, kv]


def box(w, h, d, x=0, y=0, z=0, c="#808080", e=0, t=0, **kw):
    """A box standing on y; t: how much smaller its top is."""
    return _p("box", x, y + h / 2, z, c, e, kw, w=w, h=h, d=d, taper=t)


def cyl(r, h, x=0, y=0, z=0, c="#808080", e=0, seg=None, r2=None, **kw):
    """An upright cylinder standing on y (r2: the radius of its top; seg below 10: a prism; r2 small: a roof)."""
    return _p("disc", x, y + h / 2, z, c, e, kw, r=r, h=h, seg=seg if seg else (12 if r < 5 else None), r2=r2)


def can(r, l, x=0, y=0, z=0, c="#808080", e=0, rot=0, seg=14, r2=None, **kw):
    """A lying cylinder about its middle, along z (rot=90: along x)."""
    return _p("disc", x, y, z, c, e, kw, r=r, h=l, seg=seg, r2=r2, rot=rot, pitch=kw.pop("pitch", 90))


def sph(r, x=0, y=0, z=0, c="#808080", e=0, rx=None, ry=None, rz=None, **kw):
    return _p("sphere", x, y, z, c, e, kw, r=r if rx is None else None, rx=rx, ry=ry, rz=rz if rz is not None else rx)


def dom(r, x=0, y=0, z=0, c="#808080", e=0, ry=None, rx=None, rz=None, **kw):
    return _p("dome", x, y, z, c, e, kw, r=r if rx is None else None, rx=rx, ry=ry, rz=rz)


def tor(r, t, x=0, y=0, z=0, c="#808080", e=0, seg=None, **kw):
    return _p("ring", x, y, z, c, e, kw, r=r, thick=t, seg=seg)


def hul(l, w, h, x=0, y=0, z=0, c="#808080", e=0, shape="box", **kw):
    """A body lofted along z; h is its full height, its middle lies at y."""
    return _p("hull", x, y, z, c, e, kw, len=l, wid=w, hgt=h, shape=shape)


def con(r, l, x=0, y=0, z=0, c="#808080", e=0, r2=None, **kw):
    """A cone about its middle, its tip (r2) forwards; pitch=90: upwards."""
    return _p("cone", x, y, z, c, e, kw, r=r, len=l, r2=r2)


def horn(r, l, x=0, y=0, z=0, c="#808080", e=0, **kw):
    return _p("spike", x, y, z, c, e, kw, r=r, len=l)


def cry(r, l, x=0, y=0, z=0, c="#808080", e=0, seg=6, **kw):
    return _p("crystal", x, y, z, c, e, kw, r=r, len=l, seg=seg)


def plt(pts, t, x=0, y=0, z=0, c="#808080", e=0, **kw):
    """A flat outline (a list of x, z), its middle at y."""
    s = pts if isinstance(pts, str) else ";".join("%s,%s" % (num(a), num(b)) for a, b in pts)
    return _p("plate", x, y, z, c, e, kw, pts=s, thick=t)


def fin(h, root, tip, x=0, y=0, z=0, c="#808080", e=0, sweep=0, t=1.4, **kw):
    """An upright blade in the y-z plane, standing on y."""
    return _p("fin", x, y, z, c, e, kw, h=h, root=root, tip=tip, sweep=sweep, thick=t)


def leaf(span, root, tip, x=0, y=0, z=0, c="#808080", e=0, drop=0, t=1.2, sweep=None, **kw):
    """One slope of a roof or a leaf: from x outwards along +x, its outer edge `drop` lower."""
    return _p("wing", x, y, z, c, e, kw, span=span, root=root, tip=tip, sweep=(root - tip) / 2 if sweep is None else sweep, thick=t,
              dihedral=-drop, mirror=kw.pop("m", 0))


def tube(r, l, x=0, y=0, z=0, c="#808080", **kw):
    """A barrel along z."""
    return _p("gun", x, y, z, c, 0, kw, r=r, len=l, mirror=kw.pop("m", 0))


def grit(n, w, d, y, size, c, seed=5, **kw):
    return _p("greeble", kw.pop("x", 0), y, kw.pop("z", 0), c, 0, kw, n=n, w=w, d=d, size=size, seed=seed)


def lit(r, x=0, y=0, z=0, c="#ffffff", **kw):
    kv = _p("light", x, y, z, c, 0, kw, r=r)
    return kv


# ---------------------------------------------------------------------------------------------------- moving them about
def copy(p, **kw):
    return [p[0], dict(p[1], **kw)]


def flip(p):
    q = dict(p[1])
    q["x"] = -q.get("x", 0)
    q["rot"] = -q.get("rot", 0)
    q["roll"] = -q.get("roll", 0)
    if p[0] == "plate":
        q["pts"] = ";".join("%s,%s" % (num(-float(a.split(",")[0])), a.split(",")[1]) for a in q["pts"].split(";"))
    if p[0] == "wing": q["rot"] = q["rot"] + 180
    return [p[0], q]


def both(parts):
    """The parts and their mirror images at -x."""
    return [copy(p, mirror=1) for p in flat(parts)]


def flat(parts):
    """One plain list of parts out of lists in lists (None: nothing)."""
    if not parts: return []
    if parts and isinstance(parts[0], str): return [parts]
    out = []
    for p in parts:
        if not p: continue
        out += [p] if isinstance(p[0], str) else flat(p)
    return out


def at(parts, x=0, z=0, y=0, rot=0, s=1.0, **kw):
    """The parts turned by rot, scaled by s and moved to x, y, z (kw: values set on all of them)."""
    out = []
    a = math.radians(rot)
    for p in flat(parts):
        two = p[1].get("mirror") == 1 and (abs(x) > 0.01 or rot % 360)
        for q in ([copy(p, mirror=None), flip(copy(p, mirror=None))] if two else [p]):
            kv = dict(q[1])
            if s != 1.0:
                for k in LENGTHS:
                    if isinstance(kv.get(k), (int, float)): kv[k] = kv[k] * s
                if "pts" in kv: kv["pts"] = ";".join(",".join(num(float(v) * s) for v in o.split(",")) for o in kv["pts"].split(";"))
            px, pz = kv.get("x", 0), kv.get("z", 0)
            kv["x"] = px * math.cos(a) - pz * math.sin(a) + x
            kv["z"] = px * math.sin(a) + pz * math.cos(a) + z
            kv["y"] = kv.get("y", 0) + y
            if rot % 360: kv["rot"] = (kv.get("rot", 0) + rot + 180) % 360 - 180
            kv.update(kw)
            out.append([q[0], kv])
    return out


def around(n, r, fn, start=0.0, arc=360.0):
    """fn(x, z, angle) for n places on a circle (or an arc of it); the angle turns a part's front outwards."""
    out = []
    for i in range(n):
        a = start + arc * i / (n if arc >= 360 else max(n - 1, 1))
        out += flat(fn(r * math.sin(math.radians(a)), -r * math.cos(math.radians(a)), a))
    return out


def row(n, step, fn):
    """fn(offset, index) for n places in a line about 0."""
    return [q for i in range(n) for q in flat(fn((i - (n - 1) / 2) * step, i))]


def gable(w, d, y, rise, c, over=1.5, along="z", t=1.4, **kw):
    """A pitched roof over w by d: its ridge along z (or x), its eaves at y."""
    if along == "x": return at(gable(d, w, y, rise, c, over, t=t, **kw), rot=90)
    l = leaf(w / 2 + over, d + 2 * over, d + 2 * over, y=y + rise, c=c, drop=rise * (1 + 2 * over / w), t=t, **kw)
    return [l, copy(l, rot=180)]


def beam(x1, y1, z1, x2, y2, z2, t, c, e=0, **kw):
    """A square bar from one point to another."""
    dx, dy, dz = x2 - x1, y2 - y1, z2 - z1
    l = math.sqrt(dx * dx + dy * dy + dz * dz)
    kv = box(t, t, l, (x1 + x2) / 2, 0, (z1 + z2) / 2, c, e, **kw)
    kv[1]["y"] = (y1 + y2) / 2
    kv[1]["rot"] = math.degrees(math.atan2(-dx, dz)) if dx or dz else 0
    kv[1]["pitch"] = -math.degrees(math.atan2(dy, math.hypot(dx, dz)))
    return kv


def star(n, r, r2, start=0.0):
    """The outline of a star or cog with n points."""
    return [(k * math.sin(math.radians(a)), -k * math.cos(math.radians(a)))
            for i in range(2 * n) for k, a in ((r if i % 2 == 0 else r2, start + 180.0 * i / n),)]


def ngon(n, r, start=0.0, rz=None):
    return [(r * math.sin(math.radians(start + 360 * i / n)), -(rz or r) * math.cos(math.radians(start + 360 * i / n))) for i in range(n)]


# ---------------------------------------------------------------------------------------------------- colours
def rgb(c):
    c = c.lstrip("#")
    return tuple(int(c[i:i + 2], 16) for i in (0, 2, 4))


def mix(a, b, t):
    return "#%02x%02x%02x" % tuple(int(round(p + (q - p) * t)) for p, q in zip(rgb(a), rgb(b)))


def dim(c, f):
    return "#%02x%02x%02x" % tuple(max(0, min(255, int(round(p * f)))) for p in rgb(c))


# ---------------------------------------------------------------------------------------------------- what they cost
def sides(kv, base, r):
    s = kv.get("seg")
    if not s: return max(base, min(40, int(base + r * 0.35)))
    return int(s) if s < 10 else max(3, min(40, max(int(s), int(12 + r * 0.35))))


def triangles(p):
    """About how many triangles src/Forge.cpp makes of a part (at scale 1.5)."""
    k, kv = p
    two = 2 if kv.get("mirror") == 1 else 1
    r = kv.get("r") or max(kv.get("rx") or 0, kv.get("rz") or 0) or 4
    if k == "box":
        f = 1 - kv.get("taper", 0)
        t = 2 * (min(5, int(kv["w"] * f * 0.107)) + 1) * (min(5, int(kv["d"] * f * 0.107)) + 1) + 10
    elif k == "disc": t = sides(kv, 18, r) * 9
    elif k in ("sphere", "light"):
        s = 8 if k == "light" else sides(kv, 14, r)
        t = s * (s // 2) * 2
    elif k == "dome": t = sides(kv, 14, r) * (sides(kv, 14, r) // 4 + 2) * 2
    elif k == "ring": t = (kv["seg"] if (kv.get("seg") or 20) < 10 else 20 + r * 0.4) * (6 if kv["thick"] < 0.8 else 8) * 2
    elif k == "hull": t = max(14, min(30, kv["len"] * 0.45)) * (kv.get("seg") or 15) * 2
    elif k in ("wing", "fin"): t = 150
    elif k in ("cone", "spike"): t = sides(kv, 12, r) * 9
    elif k == "gun": t = sides(kv, 12, r) * 17
    elif k == "crystal": t = kv.get("seg", 4) * 2
    elif k == "plate": t = (kv["pts"].count(";") + 1) * 6
    elif k == "greeble": t = kv["n"] * 14
    else: t = 100
    return int(t * two)
