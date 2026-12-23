"""Every people builds its own way: writes the models of all structures (data/models/structures.txt), the structures of the
grounds that are another place than their base theme (data/enemies/structures_more.txt, data/models/structures_more.txt) and
these grounds' `structures` and `landmark` lines. The same file in every part, part one's is the source (sync by copying
tools/arch and this file).

  python tools/gen_architecture.py --write [DATADIR]     write (nothing is written without it); DATADIR: this repo's data
  python tools/gen_architecture.py --sheet OUT.png [KEY ...] [--data DATADIR]   look at worlds (needs numpy and Pillow)
  python tools/gen_architecture.py --propose DATADIR ... choose a way for every building that has none yet (tools/arch/picks.txt)

How a building comes about: its name is WORLD_FUNCTION. A world (tools/arch/worlds*.py, grounds*.py) is a Kit: its colours and
how it builds thirteen simple things (a house, a hut, a mast, a tank, a dish ...). A function (tools/arch/schemes.py) has
several ways of putting these together, and picks.txt says which one a world takes, so that two worlds' radar stations share
neither outline nor construction. Stones, spores, shells and tendrils are made of the world's own growth (tools/arch/nature.py).
What only one world has is written out by hand (tools/arch/special*.py, `xx_name`).

A new world: a class with @world in worlds*.py (or one line `mixed(...)`, kit.py), its enemies in gen_structures.py, then
--propose. A new ground of its own: a Kit in grounds*.py, a row in tools/arch/places.py (which base world's structures it
stands in for, one name for each of them, and the themes), its landmarks in SIGHTS there, then --propose and --write."""
import glob
import importlib
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "arch"))
import kit
import schemes
from parts import flat, text, triangles

for f in sorted(glob.glob(os.path.join(HERE, "arch", "worlds*.py")) + glob.glob(os.path.join(HERE, "arch", "grounds*.py"))):
    importlib.import_module(os.path.basename(f)[:-3])
SPECIAL = {}
for f in sorted(glob.glob(os.path.join(HERE, "arch", "special*.py")) + glob.glob(os.path.join(HERE, "arch", "grounds*.py"))):
    for k, v in vars(importlib.import_module(os.path.basename(f)[:-3])).items():
        if callable(v) and k.partition("_")[0] in kit.WORLDS and "_" in k: SPECIAL[k] = v
from places import PLACES, SIGHTS, TITLES

PICKS = os.path.join(HERE, "arch", "picks.txt")
BUDGET = 760   # triangles: what a building may cost before its round parts get fewer sides
MOST = 1800    # and what it may cost before small things are left out (the dearest of the old ones had 2000 to 2900)


def picks():
    out = {}
    if os.path.exists(PICKS):
        for l in open(PICKS, encoding="utf-8"):
            w = l.split("#")[0].split()
            for q in w[1:]:
                a, _, b = q.partition("=")
                out[w[0] + "_" + a] = b
    return out


# ---------------------------------------------------------------------------------------------------- one model
def reach(kv):
    return kv.get("r") or max(kv.get("rx") or 0, kv.get("rz") or 0) or 4


def area(kind, kv):
    """About how much of a part one sees from above."""
    if kind == "box": return kv["w"] * kv["d"]
    if kind == "ring": return 13 * kv["r"] * kv["thick"]
    if kind == "plate":
        q = [tuple(map(float, a.split(","))) for a in kv["pts"].split(";")]
        return abs(sum(a[0] * b[1] - b[0] * a[1] for a, b in zip(q, q[1:] + q[:1]))) / 2
    if kind == "disc" and abs(kv.get("pitch") or 0) > 60: return 2 * kv["r"] * kv["h"]
    if kind in ("disc", "sphere", "dome", "light"): return 3.1 * (kv.get("rx") or reach(kv)) * (kv.get("rz") or reach(kv))
    return 3 * reach(kv)


def calm(parts):
    """Shots and pickups fly over the roofs: no large one is bright, and what glows is small or glows faintly."""
    for kind, kv in parts:
        a, e = area(kind, kv), kv.get("emit") or 0
        if e and a > 12: kv["emit"] = min(e, 0.3 if a > 45 else 0.45)
        r, g, b = (int(kv["color"][i:i + 2], 16) / 255 for i in (1, 3, 5))
        light, most = 0.3 * r + 0.55 * g + 0.15 * b, (0.5 if e else 0.62) if a > 45 else 0.66 if a > 12 and e else 1
        if light > most: kv["color"] = "#%02x%02x%02x" % tuple(int(q * most / light * 255 + 0.5) for q in (r, g, b))
    return parts


def thrift(parts, budget=BUDGET):
    """Round parts with as few sides as their size allows, and fewer still while the whole is too dear."""
    calm(parts)
    for limit, small, middle in ((0, 5.9, 0), (budget, 10, 6), (budget * 1.5, 16, 14), (budget * 2, 30, 30)):
        if limit and sum(triangles(p) for p in parts) <= limit: break
        for k, kv in parts:
            r, s = reach(kv), kv.get("seg") or 99
            if k in ("sphere", "dome") and r < small: kv["seg"] = min(s, 8 if r < 4 else 9)
            elif k == "ring" and r < (middle or 4.5): kv["seg"] = min(s, 8 if r < 7 else 9)
            elif k == "disc" and r < (3 if not limit else small * 0.6): kv["seg"] = min(s, 8)
            elif k in ("cone", "spike") and r < small: kv["seg"] = min(s, 8)
            elif k == "gun": kv["seg"] = 8
            elif k == "hull" and limit: kv["seg"] = min(s, 10 if middle < 10 else 8)
            elif k == "light" and limit > budget: kv["seg"] = 6
    return parts if sum(triangles(p) for p in parts) <= MOST else spare(parts)


def spare(parts):
    """The dear ones, made of dozens of small things: what is a pixel or two wide becomes plainer, and at last goes."""
    out = []
    for k, kv in parts:
        if k == "hull" and kv["len"] < 26 and kv.get("shape") in ("cigar", "blob", "tear"):
            # A hull always has fourteen ribs; a ball of its size looks the same from up here.
            q = {a: b for a, b in kv.items() if a not in ("len", "wid", "hgt", "shape", "round", "belly", "nose", "tail")}
            k, kv = "sphere", dict(q, rx=kv["wid"] / 2, ry=kv["hgt"] / 2, rz=kv["len"] / 2, seg=8)
        elif k == "hull": kv["seg"] = min(kv.get("seg") or 9, 6)
        elif k in ("sphere", "dome", "disc", "ring", "cone", "spike") and reach(kv) < 7: kv["seg"] = min(kv.get("seg") or 9, 6)
        out.append([k, kv])
    # Small hoops and studs, the smallest first, as long as it is too much.
    tiny = {"ring": lambda kv: kv["thick"] < 1, "fin": lambda kv: kv["root"] < 9, "disc": lambda kv: reach(kv) < 2.4, "sphere": lambda kv: reach(kv) < 2.4}
    small = sorted((p for p in out if p[0] in tiny and tiny[p[0]](p[1]) and not p[1].get("emit") and "group" not in p[1]),
                   key=lambda p: (list(tiny).index(p[0]), reach(p[1])))
    now = sum(triangles(p) for p in out)
    for p in small:
        if now <= MOST: break
        now -= triangles(p)
        out = [q for q in out if q is not p]
    return out


def ways(name):
    return schemes.POOL.get(name.partition("_")[2], {})


def make(name, radius, way=None, chosen={}):
    """The parts of a building; way: one of its function's ways (else the picked one, else one by its name)."""
    key, _, function = name.partition("_")
    K, R = kit.WORLDS[key], int(radius)
    if name in SPECIAL and not way: return thrift(flat(SPECIAL[name](K, R)))
    pool = ways(name)
    if not pool: raise KeyError("no way to build " + name)
    way = way or chosen.get(name)
    if way not in pool: way = sorted(pool)[sum(map(ord, name)) % len(pool)]
    fn = pool[way]
    if function in schemes.HEADS: return thrift(flat(fn(K, R, schemes.HEADS[function](K))))
    if function in schemes.PADS or function == "rockets": return thrift(flat(fn(K, R, None)))
    return thrift(flat(fn(K, R)))


def lines(name, parts):
    K = kit.WORLDS[name.partition("_")[0]]
    return ["model " + name] + (["  skin " + K.skin] if K.skin else []) + ["  part " + text(p) for p in parts]


# ---------------------------------------------------------------------------------------------------- the data
def read(path):
    return open(path, encoding="utf-8", newline="").read().replace("\r\n", "\n")


def save(path, s):
    if not os.path.exists(path) or read(path) != s: open(path, "w", encoding="utf-8", newline="\n").write(s)


def entries(path, word):
    """name -> its block's lines, in the file's order."""
    out, cur = {}, None
    for l in read(path).split("\n") if os.path.exists(path) else []:
        if l.startswith(word + " "): cur = out.setdefault(l.split()[1], [])
        elif not l.startswith(" "): cur = None
        elif cur is not None: cur.append(l.strip())
    return out


def value(block, key, default=""):
    return next((l[len(key) + 1:] for l in block if l.startswith(key + " ")), default)


def themes(data):
    """theme -> (file, its lines) of the campaign's grounds."""
    out = {}
    for path in sorted(glob.glob(os.path.join(data, "**", "*.txt"), recursive=True)):
        if "theme" in os.path.basename(path):
            for t, b in entries(path, "theme").items(): out[t] = (path, b)
    return out


def stand_ins(data):
    """stand-in -> the base world's structure it is there for, as the last --write noted it (structures_more.txt)."""
    path = os.path.join(data, "enemies", "structures_more.txt")
    return dict(re.findall(r"(?m)^# (\w+) stands in for (\w+)", read(path))) if os.path.exists(path) else {}


def original(line, back):
    return " ".join(back.get(w, w) for w in line.split())


def stands(T, t, back={}):
    """The structures lines a ground has, its own or its model's; back (stand_ins) undoes what this tool wrote."""
    while t in T:
        s = [l for l in T[t][1] if l.startswith("structures ")]
        if s: return [original(l, back) for l in s]
        t = value(T[t][1], "like")
    return []


def places(data, enemies):
    """The grounds of their own that this part has: key -> (structures lines per theme, [(name, title, title_en, block)])."""
    T, back = themes(data), stand_ins(data)
    out = {}
    for key, place in PLACES.items():
        here = [t for t in place["themes"].split() if t in T]
        if not here: continue
        base = place["base"]
        # What the base world has, in its order: each gets a stand-in of the same size, strength and worth, so that the ground
        # plays as before.
        slots = []
        for t in here:
            for l in stands(T, t, back):
                for n in l.split()[1:]:
                    if "=" not in n and n not in slots: slots.append(n)
        wrong = [n for n in slots if n.partition("_")[0] not in base.split()]
        if wrong: raise SystemExit("%s: stands in for %s, but its grounds have %s" % (key, base, wrong[:3]))
        lists = {r: [q.split(":") for q in re.split(r"\s*;\s*", re.sub(r"\s+", " ", place[r].strip().strip(";")))] for r in ("big", "mid", "small", "guns")}
        names, rows = {}, []
        for n in slots:
            e = enemies[n]
            r = int(float(value(e, "radius")))
            kind = "guns" if "aimhead 1" in e else {30: "big", 24: "mid", 12: "small"}[r]
            if not lists[kind]: raise SystemExit("%s: too few '%s' names, %s has none" % (key, kind, n))
            fn, de, en = (lists[kind].pop(0) + ["", ""])[:3]
            if fn.startswith("~") != ("afloat 1" in e and place.get("afloat", True)): raise SystemExit("%s: %s stands in for %s: afloat or not?" % (key, fn, n))
            fn = fn.lstrip("~")
            if not de: de, en = TITLES[fn]
            names[n] = key + "_" + fn
            b = [l for l in e if not re.match(r"(title|title_en|model) ", l)]
            if not place.get("afloat", True): b = [l for l in b if l != "afloat 1"]
            rows.append((names[n], de, en, b, n))
        if len(set(names.values())) != len(names): raise SystemExit(key + ": a name twice")
        rest = [q[0] for v in lists.values() for q in v if q[0]]
        if rest: print("  %s: more names than places: %s" % (key, " ".join(rest)))
        out[key] = ({t: [original(l, names) for l in stands(T, t, back)] for t in here}, rows)
    return out


def sights(data):
    """theme -> its `landmark` line, where places.py names one and this part has all of its landmarks."""
    have = entries(os.path.join(data, "enemies", "landmarks.txt"), "enemy")
    of = {t: k for k, place in PLACES.items() for t in place["themes"].split()}
    out = {}
    for t in themes(data):
        l = SIGHTS.get(t) or SIGHTS.get(of.get(t), "")
        if l and all(n in have for n in l.split()): out[t] = "landmark " + l
    return out


def buildings(data):
    """name -> (radius, title, title_en) of all structures, the more ones too."""
    enemies = entries(os.path.join(data, "enemies", "structures.txt"), "enemy")
    out = {}
    for n, e in enemies.items():
        if "scenery 1" in e and n.partition("_")[0] in kit.WORLDS:
            out[n] = (int(float(value(e, "radius"))), value(e, "title").strip('"'), value(e, "title_en").strip('"'))
    more = places(data, enemies)
    for key, (_, rows) in more.items():
        for n, de, en, b, _ in rows: out[n] = (int(float(value(b, "radius"))), de, en)
    return out, more


def write(data):
    chosen, back = picks(), stand_ins(data)
    all_, more = buildings(data)
    path = os.path.join(data, "models", "structures.txt")
    out, skip, seen = [], False, set()
    for l in read(path).split("\n"):
        if l.startswith("model "):
            n = l.split()[1]
            skip = n in all_
            if skip:
                seen.add(n)
                out += lines(n, make(n, all_[n][0], None, chosen))
                continue
        elif not l.startswith(" "): skip = False
        if not skip: out.append(l)
    save(path, "\n".join(out))
    models = ["# What stands on the grounds that are another place than their base theme. Written by tools/gen_architecture.py."]
    foes = ["# The structures of these grounds: each stands in for one of the base theme's and is as strong and worth as much as",
            "# that one. Written by tools/gen_architecture.py (tools/arch/places.py)."]
    for key, (_, rows) in more.items():
        for n, de, en, b, old in rows:
            models += ["", "# %s (%s)" % (de, en)] + lines(n, make(n, all_[n][0], None, chosen))
            foes += ["", "# %s stands in for %s" % (n, old), "enemy " + n, '  title "%s"' % de, '  title_en "%s"' % en, "  model " + n] + ["  " + l for l in b]
    if more:
        save(os.path.join(data, "models", "structures_more.txt"), "\n".join(models) + "\n")
        save(os.path.join(data, "enemies", "structures_more.txt"), "\n".join(foes) + "\n")
    # The grounds' lines: what this tool wrote before is undone (a ground with a model has none of its own then), and the
    # stand-ins are written in.
    new, great = {t: ls for ts, _ in more.values() for t, ls in ts.items()}, sights(data)
    for path in sorted({p for p, _ in themes(data).values()}):
        s = open(path, encoding="utf-8", newline="").read()
        crlf = "\r\n" in s
        t = s.replace("\r\n", "\n")

        def ground(m):
            name, body, ls = m[1], m[0], []
            had = re.findall(r"\n  (structures [^\n]*)", body)
            mine = any(w in back for l in had for w in l.split())
            if name in new or mine:
                ls = new.get(name) or ([] if "\n  like " in body else [original(l, back) for l in had])
                body = re.sub(r"\n  structures [^\n]*", "", body)
            if name in great:
                body, n = re.subn(r"\n  landmark [^\n]*", "\n  " + great[name], body, count=1)
                if not n: ls = ls + [great[name]]
            # After `like` or, in a ground without, in front.
            head = re.match(r"theme [^\n]*(\n  like [^\n]*)?", body)[0]
            return head + "".join("\n  " + l for l in ls) + body[len(head):]

        t = re.sub(r"(?m)^theme (\S+)[^\n]*(?:\n[ #][^\n]*)*", ground, t)
        if t != s.replace("\r\n", "\n"): open(path, "w", encoding="utf-8", newline="").write(t.replace("\n", "\r\n") if crlf else t)
    cost = sorted(sum(triangles(p) for p in make(n, a[0], None, chosen)) for n, a in all_.items())
    print("architecture: %d buildings in %d worlds, %d of them on %d grounds of their own (%d peoples); triangles mean %d, 90 %% %d, most %d" % (
        len(all_), len({n.partition("_")[0] for n in all_}), sum(len(r) for _, r in more.values()), len(new), len(more),
        sum(cost) / len(cost), cost[len(cost) * 9 // 10], cost[-1]))
    unknown = {n for l in great.values() for n in l.split()[1:]} ^ {n for n in entries(os.path.join(data, "enemies", "landmarks.txt"), "enemy")}
    print("  landmark lines of %d grounds set; not named in them: %s" % (len(great), " ".join(sorted(unknown)) or "none"))
    lost = [n for n in all_ if n.partition("_")[0] not in more and n not in seen]
    if lost: print("  no model of theirs in structures.txt:", " ".join(lost))


# ---------------------------------------------------------------------------------------------------- choosing ways
def propose(dirs):
    """For each building without a pick the way that is least like the same function elsewhere and like its own neighbours."""
    from look import apart, print_of
    chosen, sizes = picks(), {}
    for d in dirs:
        for n, a in buildings(d)[0].items(): sizes.setdefault(n, a[0])
    prints, by_function, by_world, used = {}, {}, {}, {}

    def add(n, pr, way=None):
        by_function.setdefault(n.partition("_")[2], []).append(pr)
        by_world.setdefault(n.partition("_")[0], []).append(pr)
        if way: used[(n.partition("_")[2], way)] = used.get((n.partition("_")[2], way), 0) + 1

    def picture(n, way=None):
        return print_of(make(n, sizes[n], way, chosen), sizes[n] * 1.25)

    open_ = []
    for n in sizes:
        if n in SPECIAL: add(n, picture(n))
        elif chosen.get(n) in ways(n): add(n, picture(n), chosen[n])
        else: open_.append(n)
    # Those with the fewest ways first: they have the least choice.
    open_.sort(key=lambda n: (len(ways(n)), n.partition("_")[2], n))
    for i, n in enumerate(open_):
        key, _, function = n.partition("_")
        best = None
        for way in sorted(ways(n)):
            p = picture(n, way)
            same = min([apart(p, q) for q in by_function.get(function, [])] or [1.2])
            near = min([apart(p, q) for q in by_world.get(key, [])] or [1.2])
            score = min(same, 1.2) + 0.8 * min(near, 1.2) - 0.16 * used.get((function, way), 0)
            if best is None or score > best[0]: best = (score, way, p)
        chosen[n] = best[1]
        add(n, best[2], best[1])
        if i % 100 == 0: print(i, "of", len(open_), flush=True)
    rows = {}
    for n, w in chosen.items():
        if n in sizes and n not in SPECIAL: rows.setdefault(n.partition("_")[0], []).append("%s=%s" % (n.partition("_")[2], w))
    with open(PICKS, "w", encoding="utf-8", newline="\n") as f:
        f.write("# Which of a function's ways (schemes.py) a world takes. Proposed by gen_architecture.py --propose, changed by hand\n"
                "# where another one looks better; take an entry out to have it proposed anew.\n")
        for k in sorted(rows, key=list(kit.WORLDS).index): f.write(k + " " + " ".join(sorted(rows[k])) + "\n")
    print(len(open_), "chosen")


def sheet(out, keys, data):
    from look import sheet as draw
    chosen = picks()
    items = []
    for n, a in buildings(data)[0].items():
        if keys and n.partition("_")[0] not in keys and n not in keys: continue
        p = make(n, a[0], None, chosen)
        items.append(("%s %d" % (n[:15], sum(triangles(q) for q in p)), p, a[0] * 1.2))
    print(len(items), draw(items, out, cols=14, size=112))


if __name__ == "__main__":
    args = sys.argv[1:]
    home = os.path.join(HERE, "..", "data")
    if args[:1] == ["--write"]: write(args[1] if len(args) > 1 else home)
    elif args[:1] == ["--propose"]: propose(args[1:] or [home])
    elif args[:1] == ["--sheet"]:
        if "--data" in args: home = args.pop(args.index("--data") + 1); args.remove("--data")
        sheet(args[1], args[2:], home)
    else: print(__doc__)
