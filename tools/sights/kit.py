"""The kit the capital ships and landmarks are built with: parts of the Forge's language (docs/DATA.md, "Models") with
their foot instead of their middle, things in rings and rows, and the entries that go with the models."""
import math
import random
import re


def num(v):
    if isinstance(v, float): return "%g" % round(v, 2)
    return str(v)


class Model:
    """A model: its part lines. y is always where a part stands, not its middle."""

    def __init__(s, name, comment, scale=1.0):
        s.name, s.comment, s.scale, s.p = name, comment, scale, []
        s.r = random.Random(name)

    def add(s, kind, c=None, **k):
        out = [kind]
        for a, v in k.items():
            if v is None or (a in ("x", "z", "rot", "pitch", "roll") and v == 0): continue
            out.append("%s=%s" % (a, num(v)))
        if c: out.append("color=" + c)
        s.p.append(" ".join(out))
        return s

    def box(s, x, y, z, w, h, d, c, **k): return s.add("box", c, x=x, y=y + h / 2.0, z=z, w=w, h=h, d=d, **k)

    def cyl(s, x, y, z, r, h, c, r2=None, seg=14, **k): return s.add("disc", c, x=x, y=y + h / 2.0, z=z, r=r, r2=r2, h=h, seg=seg, **k)

    def dome(s, x, y, z, r, c, ry=None, seg=12, **k): return s.add("dome", c, x=x, y=y, z=z, r=r, ry=ry if ry else r * 0.7, seg=seg, **k)

    def ball(s, x, y, z, r, c, ry=None, seg=12, **k): return s.add("sphere", c, x=x, y=y, z=z, r=r, ry=ry, seg=seg, **k)

    def ring(s, x, y, z, r, t, c, seg=24, **k): return s.add("ring", c, x=x, y=y, z=z, r=r, thick=t, seg=seg, **k)

    def light(s, x, y, z, r, c, **k): return s.add("light", c, x=x, y=y, z=z, r=r, **k)

    def grb(s, x, y, z, w, d, n, size, c, seed=None, **k): return s.add("greeble", c, x=x, y=y, z=z, w=w, d=d, n=n, size=size, seed=seed if seed else s.r.randint(1, 9999), **k)

    def hull(s, x, y, z, l, w, h, shape, c, **k): return s.add("hull", c, x=x, y=y, z=z, len=l, wid=w, hgt=h, shape=shape, **k)

    def engine(s, x, y, z, r, l, glow, c, **k): return s.add("engine", c, x=x, y=y, z=z, r=r, len=l, glow=glow, **k)

    def gun(s, x, y, z, r, l, c, **k): return s.add("gun", c, x=x, y=y, z=z, r=r, len=l, **k)

    def wing(s, x, y, z, span, root, tip, sweep, c, thick=4.0, **k): return s.add("wing", c, x=x, y=y, z=z, span=span, root=root, tip=tip, sweep=sweep, thick=thick, **k)

    def fin(s, x, y, z, h, root, tip, sweep, c, thick=3.0, **k): return s.add("fin", c, x=x, y=y, z=z, h=h, root=root, tip=tip, sweep=sweep, thick=thick, **k)

    def crystal(s, x, y, z, r, l, c, **k): return s.add("crystal", c, x=x, y=y, z=z, r=r, len=l, **k)

    def plate(s, pts, y, t, c, **k): return s.add("plate", c, y=y, thick=t, pts='"' + ";".join("%s,%s" % (num(float(a)), num(float(b))) for a, b in pts) + '"', **k)

    def disk(s, rx, rz, y, t, c, n=28, wob=0.0, x=0, z=0, **k):
        """A flat round (or ragged) plate."""
        pts = [((1 + s.r.uniform(-wob, wob)) * rx * math.sin(2 * math.pi * i / n), (1 + s.r.uniform(-wob, wob)) * rz * math.cos(2 * math.pi * i / n)) for i in range(n)]
        return s.plate(pts, y, t, c, x=x, z=z, **k)

    def turret(s, x, y, z, r, c, gun, n=2, back=False):
        """A gun turret of a capital ship, seen from above."""
        s.cyl(x, y, z, r * 1.15, r * 0.35, gun, seg=12)
        s.box(x, y + r * 0.3, z, r * 1.5, r * 0.6, r * 1.6, c, taper=0.2)
        for i in range(n):
            dx = (i - (n - 1) / 2.0) * r * 0.55
            s.gun(x + dx, y + r * 0.6, z + (r * 1.6 if back else -r * 1.6), r * 0.14, r * 2.2, gun, mirror=0)
        return s

    def __str__(s):
        return "\n# %s\nmodel %s%s\n" % (s.comment, s.name, "" if s.scale == 1.0 else " scale=%g" % s.scale) + "".join("  part %s\n" % q for q in s.p)


def around(n, r, start=0.0, arc=360.0, rz=None):
    """n places on a circle (or an ellipse, or a part of one): x, z, the turn that points outwards."""
    out = []
    for i in range(n):
        a = math.radians(start + arc * i / (n if arc >= 360.0 else max(1, n - 1)))
        x, z = r * math.sin(a), -(rz if rz else r) * math.cos(a)
        out.append((x, z, math.degrees(math.atan2(x * ((rz or r) / r), -z * (r / (rz or r))) if rz else a)))
    return out


def star(n, r0, r1, start=0.0):
    """The outline of a star with n rays."""
    return [((r1 if i % 2 == 0 else r0) * math.sin(math.radians(start + 180.0 * i / n)), -(r1 if i % 2 == 0 else r0) * math.cos(math.radians(start + 180.0 * i / n))) for i in range(2 * n)]


class Set:
    """All of one part: models, capital ships, landmarks."""

    def __init__(s): s.ships, s.sights, s.entries, s.capitals = [], [], [], []

    def capital(s, m, side, role, speed, weight=1.0, guns=None, cable=None, turrets=()):
        s.ships.append(m)
        t = ["capital " + m.name, "  side " + side, "  role " + role, "  speed %g" % speed]
        if weight != 1.0: t.append("  weight %g" % weight)
        if guns: t.append("  guns " + guns)
        if cable: t.append("  cable " + cable)
        if turrets: t.append("  turrets " + " ".join("%g,%g,%g" % q for q in turrets))
        s.capitals.append("\n".join(t) + "\n")

    def sight(s, m, title, en, radius, site, acts=(), afloat=False, aimhead=False):
        # Large glowing parts would outshine what flies over them: a landmark glows half as much as a ship would.
        m.p = [re.sub(r"emit=([0-9.]+)", lambda q: "emit=%g" % round(float(q.group(1)) * 0.5, 3), p) for p in m.p]
        s.sights.append(m)
        t = ["enemy " + m.name, '  title "%s"' % title, '  title_en "%s"' % en, "  model " + m.name, "  kind ground", "  scenery 1", "  invulnerable 1", "  solid 0",
             "  hp 9999", "  radius %g" % radius, "  score 0", "  face fixed", "  life 900", "  site " + site]
        if afloat: t.append("  afloat 1")
        if aimhead: t.append("  aimhead 1")
        t += ["  act " + a for a in acts]
        s.entries.append("\n".join(t) + "\n")
