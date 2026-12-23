"""More peoples of part two's own grounds (see grounds1.py)."""
from kit import *
from schemes import missile, spinning, legs


# ---------------------------------------------------------------------------------------------------- the founders' terraces
@world
class Tr(Kit):
    """The founders' terraces: quarter circles of steps against a retaining wall, pools on them, one lone cypress each."""
    c, d, l, a, b, g, w = "#9c9484", "#5a564e", "#b8b0a0", "#4a6a4c", "#7a7468", "#ffe0a0", "#e0a0ff"

    def fan(K, r, h, n=3, x=0, z=0, rot=0, cs=None):
        """Quarter circles one on the other, their corner at the back right."""
        P = []
        for i in range(n):
            q = r * (1 - i * 0.62 / n)
            pts = [(0, 0)] + [(-q * math.cos(math.radians(t)), -q * math.sin(math.radians(t))) for t in range(0, 91, 18)]
            P.append(plt([(px + r / 2, pz + r / 2) for px, pz in pts], h / n, y=h * (i + 0.5) / n, c=(cs or [K.b, K.c, K.l])[i % 3]))
        return at(P, x, z, rot=rot)

    def tree(K, h, x=0, z=0, y=0):
        return con(h * 0.2, h, x, y + h / 2, z, K.a, pitch=90, r2=0.4)

    def house(K, w, d, h=14):
        r = min(w, d)
        return [K.fan(r * 0.92, h * 0.8, 4, 0, 0), box(r * 0.95, h * 0.9, 3, z=r * 0.47, c=K.l), box(3, h * 0.9, r * 0.95, x=r * 0.47, c=K.l), box(r * 0.26, h * 0.4, r * 0.26, r * 0.26, h * 0.7, r * 0.26, K.b), K.tree(h, -r * 0.3, r * 0.24, h * 0.1), cyl(r * 0.09, 0.8, -r * 0.02, h * 0.42, -r * 0.04, "#4a7a88", 0.12), lit(1.3, r * 0.2, h * 0.9, r * 0.08, K.g), lit(1.3, r * 0.08, h * 0.9, r * 0.24, K.g)]

    def hut(K, r, h=12):
        return [K.fan(r * 1.8, h * 0.6, 2), box(r * 0.9, h * 0.6, r * 0.9, r * 0.4, h * 0.3, r * 0.4, K.l), lit(1.1, r * 0.4, h * 0.6, -r * 0.2, K.g)]

    def base(K, r):
        return [cyl(r, 1.6, c=K.b), cyl(r * 0.8, 1.4, y=1.5, c=K.c), around(3, r * 0.88, lambda x, z, a: box(r * 0.3, 3, 2, x, 0, z, K.l, rot=a))]

    def mast(K, h):
        return [K.fan(12, 5, 2), cyl(1.6, h, c=K.l, seg=8), sph(3, y=h, c=K.b), K.top(h + 3.6), K.tree(h * 0.4, -4, -3)]

    def tank(K, r):
        return [cyl(r, r * 0.5, c=K.c), cyl(r * 0.84, 0.8, y=r * 0.5, c="#4a7a88", e=0.12), K.fan(r, r * 0.9, 3, r * 0.4, r * 0.4)]

    def dish(K, r):
        return [cyl(r, 1.4, c=K.l, pitch=20), cyl(r * 0.78, 0.8, y=0.9, c="#4a7a88", e=0.1, pitch=20), fin(r * 0.7, r * 0.7, 2, y=1, c=K.b)]

    def arm(K, l):
        return [box(l, 2, 3, y=-1, c=K.l), row(4, l * 0.24, lambda x, i: box(l * 0.14, 1, 1.4, x, 1, 0, K.b))]

    def rim(K, r):
        return around(4, r * 0.94, lambda x, z, a: [plt([(-r * 0.5, 0), (-r * 0.36, -3), (r * 0.36, -3), (r * 0.5, 0), (r * 0.4, 2), (-r * 0.4, 2)], 4, x, 2, z, K.c, rot=a), K.tree(8, x * 0.8, z * 0.8)], 45)

    def gun(K):
        return [K.fan(15, 6, 3, 0, 3, 45), tube(1.8, 16, 0, 5, -10, K.d), lit(1, 0, 7, 3, K.g)]

    def cargo(K, s):   # a pot with a small tree
        return [cyl(s * 0.22, s * 0.34, c=K.l, r2=s * 0.3, seg=9), sph(s * 0.3, y=s * 0.54, c=K.a, seg=9)]

    def sheet(K, w, d):
        return [box(w, 1, d, c=K.c), box(w * 0.8, 0.7, d * 0.6, y=0.8, c="#4a7a88", e=0.1)]

    def lamp(K, h):
        return [cyl(3.4, 1.6, c=K.b), cyl(1.1, h, c=K.l, seg=8), cyl(3, 1, y=h, c=K.l, r2=2.4), sph(2, y=h + 2, c=K.g, e=0.9, seg=8)]

    def wall(K, l):
        return [box(l, 5, 3, c=K.c), box(l * 1.04, 1, 4, y=5, c=K.l), row(3, l * 0.34, lambda x, i: K.tree(6, x, 3.6))]


def tr_cascade(K, R):   # water over five round steps
    return [row(5, 1, lambda q, i: [cyl(26 - i * 4.4, 3, i * 1.5 - 3, i * 3, i * 3 - 6, [K.b, K.c, K.l][i % 3]), box(5, 0.8, 7, i * 1.5 - 3, 3 + i * 3, i * 7.4 - 29, "#5a94a4", 0.15)]), cyl(6, 0.8, 3, 15, 6, "#5a94a4", 0.15), K.tree(14, -17, 12, 3), K.tree(12, 19, 10, 3), lit(1.5, 3, 17, 12, K.g)]


def tr_stairs(K, R):
    return [row(7, 7, lambda z, i: box(40 - i * 1.6, 3 + i * 2.4, 7.4, 0, 0, z, K.c if i % 2 else K.b)), both(box(5, 9, 50, 22, 0, 0, K.l, t=0.1)), both(row(3, 17, lambda z, i: K.tree(10, 22, z, 9))), box(18, 9, 9, y=17, z=21, c=K.l), box(9, 6, 0.9, y=17.4, z=16.4, c=K.d), lit(1.4, 0, 27, 20, K.g)]


def tr_moondial(K, R):
    return [cyl(23, 2, c=K.b), tor(20, 1.6, y=2.4, c=K.l), cyl(13, 1.4, y=1.6, c=K.c), sph(9, -3, 3, 2, "#c8c4b4"), sph(8.6, 0, 4.4, -1, K.b), around(12, 20, lambda x, z, a: box(1.4, 3, 3, x, 2, z, K.d if int(a) % 90 else K.g, 0 if int(a) % 90 else 0.6, rot=a))]


# ---------------------------------------------------------------------------------------------------- the bees' garden
@world
class Bq(Kit):
    """The bee garden: straw skeps, comb frames in racks, flowers as big as roofs, paths of wax."""
    c, d, l, a, b, g, w = "#a8843c", "#4f3f2c", "#c8ac68", "#8a6ab0", "#5a7a48", "#ffe070", "#ff80c0"
    skin = "grown"

    def skep(K, r, h, x=0, z=0, y=0, c=None):
        """A coil of straw."""
        return [cyl(r * k, h * 0.26, x, y + h * 0.25 * i, z, [c or K.c, K.l][i % 2], r2=r * k * 0.93) for i, k in enumerate((1, 0.94, 0.78, 0.5))]

    def frame(K, w, h, x=0, z=0, y=0, rot=0):
        """A frame of comb, upright."""
        return at([box(w, h, 1.8, c=K.l), box(w * 0.86, 1, 2.6, y=h, c=K.d), row(3, w * 0.28, lambda q, i: cyl(w * 0.1, 0.8, q, h + 0.4, 0, K.g if i == 1 else K.c, 0.4 if i == 1 else 0, seg=6))], x, z, y, rot=rot)

    def flower(K, r, x=0, z=0, y=0, c=None, n=6):
        return [around(n, r * 0.6, lambda px, pz, a: sph(0, x + px, y, z + pz, c or K.a, rx=r * 0.27, ry=1.2, rz=r * 0.44, rot=a, seg=9)), sph(r * 0.26, x, y + 1, z, K.g, 0.2, seg=9)]

    def house(K, w, d, h=14):
        return [plt(ngon(6, w * 0.5, 30, d * 0.5), 1.6, y=0.8, c=K.d), K.skep(w * 0.2, h, -w * 0.2, d * 0.14), K.skep(w * 0.15, h * 0.8, w * 0.24, d * 0.2, 0, K.b), K.skep(w * 0.13, h * 0.66, w * 0.02, -d * 0.24), K.flower(w * 0.2, w * 0.3, -d * 0.16, 6), beam(-w * 0.2, h * 0.5, d * 0.14, w * 0.24, h * 0.5, d * 0.2, 1.8, K.l), lit(1.4, -w * 0.2, h * 0.3, -d * 0.08, K.g), lit(1.3, w * 0.02, h * 0.3, -d * 0.38, K.g)]

    def hut(K, r, h=12):
        return [K.skep(r * 0.94, h), sph(1.6, 0, h * 0.26, -r, K.g, 0.9, seg=8)]

    def base(K, r):
        return [plt(ngon(6, r, 30), 2.6, y=1.3, c=K.d), around(6, r * 0.6, lambda x, z, a: cyl(r * 0.27, 1, x, 2.4, z, K.l if int(a) % 120 else K.c, seg=6))]

    def mast(K, h):
        return [cyl(1.6, h * 0.9, c=K.b, r2=1, seg=8), K.flower(h * 0.24, 0, 0, h * 0.9), both(sph(0, 3.4, h * 0.4, 0, K.b, rx=3.4, ry=0.9, rz=1.8, seg=8)), sph(3, c=K.d, seg=8)]

    def tank(K, r):   # a honey jar
        return [cyl(r * 0.84, r * 1.1, c="#b8782c", e=0.08), cyl(r * 0.9, 1.6, y=r * 1.1, c=K.d), cyl(r * 0.8, 1.4, y=r * 1.1 + 1.4, c=K.l), can(1.2, r * 1.4, r * 0.3, r * 1.4 + 1.6, 0, K.d, rot=60, seg=6)]

    def dish(K, r):
        return [K.flower(r, 0, 0, 0, None, 8), sph(1.6, y=3, c=K.w, e=0.6, seg=8)]

    def arm(K, l):
        return [can(1.3, l, c=K.d, rot=90, seg=6), row(3, l * 0.32, lambda x, i: at(K.frame(l * 0.2, 5, 0, 0, -5), x, 0))]

    def rim(K, r):
        return around(12, r, lambda x, z, a: cyl(r * 0.2, 2 + int(a / 30) % 3, x, 0, z, [K.c, K.l, K.b][int(a / 30) % 3], seg=6))

    def gun(K):
        return [K.skep(6, 7, 0, 3), con(2.8, 14, 0, 4, -8, K.d, r2=1.6), tor(2.4, 0.8, 0, 4, -14, K.a, pitch=90, seg=8), sph(1.7, 0, 4, -15, K.g, 0.9, seg=8)]

    def cargo(K, s):
        return [K.frame(s * 0.7, s * 0.5, 0, -s * 0.2), K.frame(s * 0.7, s * 0.5, 0, s * 0.1), sph(s * 0.12, s * 0.3, s * 0.12, s * 0.4, K.a, seg=8)]

    def sheet(K, w, d):
        return [plt(ngon(6, w * 0.5, 30, d * 0.56), 1.2, c=K.l), row(3, w * 0.24, lambda x, i: cyl(w * 0.1, 1, x, 0.4, 0, K.c, seg=6))]

    def lamp(K, h):
        return [beam(0, 0, 0, 0, h, 1, 1, K.b), K.flower(3.6, 0, 1, h, K.a, 5), lit(1.5, 0, h + 1.8, 1, K.g)]

    def wall(K, l):
        return [row(4, l * 0.25, lambda x, i: sph(0, x, 1, 0, K.b, rx=l * 0.14, ry=5, rz=3)), row(3, l * 0.3, lambda x, i: sph(1.6, x, 5.4, i % 2 - 0.5, K.a if i % 2 else K.g, 0.1, seg=8))]


def bq_skepring(K, R):
    return [around(6, 16, lambda x, z, a: K.skep(6, 9 + int(a) // 60 % 2 * 3, x, z, 0, K.c if int(a) % 120 else K.b)), K.flower(13, 0, 0, 5, "#b06a8a", 7), cyl(22, 1.2, c=K.d, seg=6)]


def bq_combhouse(K, R):   # a house of standing combs
    return [box(48, 2, 42, c=K.d), row(6, 7, lambda z, i: K.frame(40 - i % 2 * 8, 13 + i % 3 * 2, 0, z)), both(box(3, 18, 44, 22, 0, 0, K.b)), both(row(3, 14, lambda z, i: lit(1.3, 22, 19, z, K.g)))]


def bq_greatflower(K, R):
    return [cyl(3.4, 20, c=K.b, seg=8), around(8, 12, lambda x, z, a: sph(0, x, 20, z, K.a if int(a) % 90 else "#b08ac8", rx=5.4, ry=1.6, rz=10, rot=a, pitch=-12)), sph(0, y=21, c=K.g, e=0.12, rx=6.4, ry=3.6, rz=6.4), around(5, 21, lambda x, z, a: sph(0, x, 3, z, K.b, rx=4, ry=1.4, rz=7, rot=a + 30))]


# ---------------------------------------------------------------------------------------------------- the meridian
@world
class Me(Kit):
    """The meridian: half hoops standing in a line, a scale running through every building, weights on both sides of it."""
    c, d, l, a, b, g, w = "#5a4a78", "#241d36", "#9486b4", "#c09a48", "#3c4a78", "#e0a0ff", "#ffd060"

    def hoop(K, r, x=0, z=0, y=0, rot=0, t=1.8, c=None):
        """A standing hoop, half in the ground."""
        return at(tor(r, t, 0, 0, 0, c or K.l, pitch=90), x, z, y, rot=rot)

    def scale_(K, l, x=0, y=0, z=0, rot=0):
        n = int(l / 4)
        return at([box(3, 1, l, c=K.a), row(n, l / n, lambda q, i: box(7 if i % 4 == 0 else 4.4, 0.7, 0.8, 0, 0.8, q, K.g if i % 4 == 0 else K.l, 0.5 if i % 4 == 0 else 0))], x, z, y, rot=rot)

    def house(K, w, d, h=15):
        return [box(w * 0.36, h * 0.6, d * 0.9, c=K.c, t=0.1), row(4, d * 0.24, lambda z, i: K.hoop(w * (0.46 - abs(i - 1.5) * 0.06), 0, z, 0)), K.scale_(d * 0.86, 0, h * 0.62, 0), both(sph(w * 0.13, w * 0.34, w * 0.08, d * 0.02, K.b)), both(cyl(w * 0.07, 1, w * 0.34, w * 0.2, d * 0.02, K.a, seg=8))]

    def hut(K, r, h=12):
        return [cyl(r * 0.7, h * 0.6, c=K.c, seg=9), K.hoop(r * 0.96, 0, 0, 0, 45), K.hoop(r * 0.96, 0, 0, 0, -45), sph(2, y=h * 0.7, c=K.g, e=0.7, seg=8)]

    def base(K, r):
        return [cyl(r * 0.9, 2.4, c=K.d), K.scale_(r * 1.7, 0, 2.4), both(box(r * 0.3, 3, r, r * 0.8, 0, 0, K.b))]

    def mast(K, h):
        return [box(3, h, 3, c=K.c, t=0.5), K.hoop(h * 0.2, 0, 0, h * 0.7, 0, 1.2, K.a), K.hoop(h * 0.13, 0, 0, h * 0.7, 90, 1), sph(2.2, y=h * 0.7, c=K.g, e=0.8, seg=8), sph(1.6, y=h + 1, c=K.a, seg=8)]

    def tank(K, r):
        return [sph(0, y=r * 0.6, c=K.b, rx=r * 0.8, ry=r * 0.76, rz=r * 0.8), K.hoop(r * 0.96, 0, 0, r * 0.4), box(r * 0.36, 1, r * 1.3, y=r * 1.3, c=K.a), cyl(r * 0.94, 2, c=K.d)]

    def dish(K, r):
        return [tor(r, 1.4, c=K.a, pitch=20), box(r * 0.3, 1, r * 1.9, c=K.l, pitch=20), sph(r * 0.36, c=K.b), sph(1.6, 0, r * 0.4, 0, K.g, 0.8, seg=8)]

    def arm(K, l):
        return [at(K.scale_(l), rot=90), both(sph(2.6, l * 0.42, -2, 0, K.b, seg=8))]

    def rim(K, r):
        return [tor(r, 1.4, y=1, c=K.l), around(12, r, lambda x, z, a: box(1.4 if int(a) % 90 else 3, 4 if int(a) % 90 else 8, 4, x, 0, z, K.a if int(a) % 90 else K.c, rot=a))]

    def gun(K):
        return [box(7, 5, 12, z=1, c=K.c), K.hoop(6.4, 0, 1, 3), tube(1.5, 17, 0, 4, -10, K.d), K.hoop(3.4, 0, -11, 4, 0, 1, K.a), sph(1.6, 0, 6, 1, K.g, 0.8, seg=8)]

    def cargo(K, s):   # a weight
        return [cyl(s * 0.34, s * 0.4, c=K.b, r2=s * 0.26, seg=9), K.hoop(s * 0.2, 0, 0, s * 0.42, 0, 1, K.a)]

    def sheet(K, w, d):
        return [box(w, 1, d, c=K.c), box(w * 0.94, 0.6, 1.2, y=0.8, c=K.a), row(5, w * 0.2, lambda x, i: box(0.8, 0.6, d * 0.5, x, 0.8, 0, K.l))]

    def lamp(K, h):
        return [cyl(3, 2, c=K.d, seg=8), cyl(1, h, c=K.l, seg=6), K.hoop(3, 0, 0, h + 1, 0, 0.8, K.a), sph(1.8, y=h + 1, c=K.g, e=1, seg=8)]

    def wall(K, l):
        return [row(4, l * 0.25, lambda x, i: K.hoop(l * 0.12, x, 0, 0, 0, 1.4, K.l if i % 2 else K.c)), box(l, 1.4, 3, c=K.d)]


def me_transit(K, R):   # the hall under the line of noon
    return [row(7, 8, lambda z, i: K.hoop(26 - abs(i - 3) * 2.6, 0, z, 0, 0, 2, K.l if i % 2 else K.a)), K.scale_(54, 0, 3, 0), box(40, 2.4, 54, c=K.d), both(box(8, 7, 40, 14, 2, 0, K.c, t=0.2)), sph(4, y=8, c=K.g, e=0.7)]


def me_scales(K, R):   # two pans in balance
    return [box(9, 26, 9, c=K.c, t=0.5), at(K.scale_(44), 0, 0, 27, rot=90), both(cyl(8, 2, 18, 12, 0, K.a, r2=9)), both(row(3, 1, lambda q, i: beam(18, 27, 0, 18 + q * 7, 13, abs(q) * 7 - 4, 0.6, K.l))), sph(4, 18, 17, 0, K.b), box(6, 5, 6, -18, 14, 0, K.l), cyl(17, 2, c=K.d), sph(2.4, y=30, c=K.g, e=0.9, seg=8)]


def me_sealring(K, R):
    return [cyl(22, 2.4, c=K.d), around(8, 17, lambda x, z, a: [cyl(5, 5, x, 2, z, K.c if int(a) % 90 else K.b, seg=8), box(5, 0.7, 1, x, 7, z, K.g, 0.5, rot=a)]), K.hoop(13, 0, 0, 3, 30, 2, K.a), K.hoop(13, 0, 0, 3, 120, 2, K.a), sph(5, y=8, c=K.g, e=0.35)]


# ---------------------------------------------------------------------------------------------------- the examiners
@world
class Ex(Kit):
    """The examiners' yards: numbered boxes in a grid of white lines, gauges, lamps on brackets that look down on everything."""
    c, d, l, a, b, g, w = "#7a7c74", "#33352f", "#a8aaa0", "#c0563a", "#565c60", "#f8ffd0", "#ff5040"

    def cell(K, w, d, h, x=0, z=0, rot=0, c=None, n=1):
        """A cabin with its number in bars on the roof."""
        return at([box(w, h, d, c=c or K.c), box(w * 0.86, 0.8, d * 0.86, y=h, c=K.b), row(n, 2.4, lambda q, i: box(1.2, 0.8, d * 0.4, q, h + 0.7, 0, K.l))], x, z, rot=rot)

    def lookdown(K, h, x=0, z=0, rot=0):
        """A lamp on a bracket."""
        return at([box(2, h, 2, c=K.d), beam(0, h, 0, 0, h + 3, -8, 1.6, K.l), box(7, 2, 4, 0, h + 1.6, -9, K.b), box(5.6, 0.8, 2.8, 0, h + 3.4, -9, K.g, 0.7)], x, z, rot=rot)

    def house(K, w, d, h=12):
        return [box(w * 0.98, 1, d * 0.98, c=K.d), K.cell(w * 0.4, d * 0.4, h, -w * 0.24, d * 0.22, 0, None, 1), K.cell(w * 0.4, d * 0.4, h * 0.7, w * 0.24, d * 0.22, 0, None, 2), K.cell(w * 0.4, d * 0.36, h * 0.8, w * 0.24, -d * 0.24, 0, None, 3), box(w * 0.4, 0.8, d * 0.36, -w * 0.24, 0.8, -d * 0.24, K.b), box(1.2, 0.7, d * 0.94, y=1, c=K.l), K.lookdown(h * 1.2, -w * 0.24, -d * 0.02), box(w * 0.2, 3, d * 0.2, -w * 0.24, 1, -d * 0.26, K.a)]

    def hut(K, r, h=11):
        return [K.cell(r * 1.6, r * 1.6, h * 0.8, 0, 0, 0, None, 2), box(r * 1.8, 1, r * 0.5, y=h * 0.6, z=-r * 0.9, c=K.a), lit(1.1, 0, h * 0.5, -r * 0.9, K.g)]

    def base(K, r):
        return [box(r * 1.8, 2, r * 1.8, c=K.d), around(4, r * 0.8, lambda x, z, a: box(r * 1.6, 0.8, 1.4, x, 2, z, K.l, rot=a)), around(4, r * 1.1, lambda x, z, a: box(3, 3.4, 3, x, 0, z, K.a), 45)]

    def mast(K, h):
        return [box(2.4, h, 2.4, c=K.b), row(6, h * 0.12, lambda y, i: box(5 if i % 2 else 3.4, 0.9, 2.8, 0, h * 0.5 + y, 0, K.l if i % 2 else K.a)), K.lookdown(h * 0.8), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 0.86, r * 1.2, c=K.c), cyl(r * 0.7, 0.8, y=r * 1.2, c=K.d), at(box(r * 0.16, 0.8, r * 1.1, y=r * 1.2 + 0.7, z=-r * 0.1, c=K.a), rot=40), around(6, r * 0.76, lambda x, z, a: box(1, 1, 2, x, r * 1.2 + 0.6, z, K.l, rot=a), -100), box(r * 0.4, r * 1.3, 3, z=r * 0.86, c=K.b)]

    def dish(K, r):
        return [cyl(r, 1.6, c=K.b, pitch=22), cyl(r * 0.86, 0.8, y=1, c=K.d, pitch=22), box(r * 0.14, 0.8, r, 0, 2, -r * 0.2, K.a, pitch=22, rot=30), row(3, r * 0.5, lambda x, i: box(1, 0.8, 2, x, 3, -r * 0.6, K.l, pitch=22))]

    def arm(K, l):
        return [box(l, 1.8, 1.8, c=K.b), row(3, l * 0.36, lambda x, i: [box(l * 0.16, 1.4, 4, x, -1, 0, K.l), lit(0.9, x, -1.6, -2, K.g)])]

    def rim(K, r):
        return around(4, r, lambda x, z, a: [box(r * 1.1, 1, 1.4, x, 3, z, K.l, rot=a), row(3, 1, lambda q, i: at(box(1.4, 4, 1.4, q * r * 0.46, 0, -r, K.a if q else K.b), rot=a))])

    def gun(K):
        return [box(9, 5, 11, z=2, c=K.c), box(4, 0.7, 8, y=5, z=2, c=K.l), tube(1.4, 17, 0, 3.4, -10, K.d), cyl(3, 1.4, 5.6, 3, 1, K.b, seg=9), cyl(2.2, 0.8, 5.6, 4.4, 1, K.g, 0.4, seg=9), lit(1, 0, 6.4, 5, K.w)]

    def cargo(K, s):
        return [box(s * 0.7, s * 0.5, s * 0.7, c=K.b), box(s * 0.5, 0.7, s * 0.14, y=s * 0.5, c=K.l), box(s * 0.14, 0.7, s * 0.4, y=s * 0.5, c=K.a)]

    def sheet(K, w, d):
        return [box(w, 0.9, d, c=K.b), row(3, w * 0.32, lambda x, i: box(0.8, 0.6, d, x, 0.7, 0, K.l)), row(2, d * 0.5, lambda z, i: box(w, 0.6, 0.8, 0, 0.7, z, K.l))]

    def lamp(K, h):
        return [box(3.4, 1.4, 3.4, c=K.a), box(1.2, h, 1.2, c=K.b), box(7, 1.4, 3.4, y=h, c=K.d), box(5.6, 0.7, 2, y=h + 1.2, c=K.g, e=1)]

    def wall(K, l):
        return [row(4, l * 0.25, lambda x, i: box(l * 0.22, 4, 1.8, x, 0, 0, K.a if i % 2 else K.l)), box(l, 1, 1, y=4.4, c=K.b)]


def ex_gridyard(K, R):
    return [box(56, 1, 56, c=K.d), row(4, 18, lambda q, i: [box(1.2, 0.7, 54, q, 1, 0, K.l), box(54, 0.7, 1.2, 0, 1, q, K.l)]), row(3, 18, lambda x, i: row(3, 18, lambda z, j: K.cell(12, 12, 4 + (i * 2 + j) % 3 * 3, x, z, 0, None, 1 + (i + j) % 3) if (i + j) != 2 else box(9, 2.4, 13, x, 1, z, K.a, rot=8))), K.lookdown(17, 9, 9, 45)]


def ex_weighbridge(K, R):
    return [box(26, 2, 50, c=K.b), box(20, 0.8, 44, y=2, c=K.l), row(5, 8, lambda z, i: box(20, 0.6, 1, 0, 2.7, z, K.d)), hul(24, 9, 7, -2, 6, 2, K.a, shape="wedge", rot=8), K.cell(11, 18, 11, 18, 4, 0, None, 2), cyl(6, 1.4, 18, 12, -11, K.l), at(box(1.2, 0.8, 5, y=13.4, z=-1, c=K.a), 18, -11, rot=50), box(9, 12, 9, 18, 0, -11, K.c), K.lookdown(15, 18, 14, -90)]


def ex_gaugewall(K, R):
    return [box(48, 13, 16, z=4, c=K.c), row(3, 15, lambda x, i: [cyl(6.4, 1.4, x, 13, 4, K.b), cyl(5.2, 0.7, x, 14.4, 4, K.d), at(box(1.1, 0.7, 5, y=15, z=-1.6, c=K.a), x, 4, rot=[-50, 20, 80][i])]), both(K.lookdown(12, 18, -6)), box(50, 1, 12, z=-12, c=K.d), row(6, 8, lambda x, i: box(4.4, 0.7, 1.2, x, 1, -14, K.l))]


# ---------------------------------------------------------------------------------------------------- the smugglers
@world
class Sg(Kit):
    """The smugglers' bend: tarpaulins over everything, ropes and pegs, boats lying upside down as roofs, no two alike."""
    c, d, l, a, b, g, w = "#5c6a5a", "#2c2e2c", "#94907a", "#a8683a", "#6a4f5a", "#ffc860", "#60ffb0"

    def tarp(K, w, d, h, x=0, z=0, rot=0, c=None, lift=0):
        """Cloth over a ridge pole, its corners pulled out to pegs."""
        c = c or K.c
        P = [leaf(w / 2, d * 0.8, d * 1.16, y=h, c=c, drop=h - 1 - lift, t=0.9, s="plain", sweep=-d * 0.18)]
        return at([P[0], copy(P[0], rot=180), beam(0, h + 0.4, -d * 0.5, 0, h + 0.4, d * 0.5, 0.9, K.d), around(4, 1, lambda px, pz, a: cyl(0.9, 2.4, math.copysign(w * 0.56, px), 0, math.copysign(d * 0.6, pz), K.l, seg=5), 45)], x, z, rot=rot)

    def boat(K, l, w, h, x=0, z=0, y=0, rot=0, c=None):
        """A boat keel up."""
        return at([hul(l, w, h, 0, h * 0.2, 0, c or K.a, shape="tear"), box(1, 1, l * 0.8, y=h * 0.68, c=K.d), row(3, l * 0.2, lambda q, i: box(w * 0.8, 0.7, 1, 0, h * 0.6, q, K.l))], x, z, y, rot=rot)

    def house(K, w, d, h=13):
        return [K.boat(d * 0.9, w * 0.4, h * 0.9, -w * 0.22, 0, 2, 6), K.tarp(w * 0.46, d * 0.46, h * 0.8, w * 0.22, d * 0.2, -8), K.tarp(w * 0.4, d * 0.32, h * 0.6, w * 0.2, -d * 0.24, 80, K.b), box(w * 0.14, h * 0.4, d * 0.14, w * 0.02, 0, -d * 0.02, K.l, rot=20), lit(1.4, w * 0.02, h * 0.6, -d * 0.04, K.g), beam(-w * 0.16, h * 0.9, 0, w * 0.24, h * 0.8, d * 0.2, 0.7, K.l)]

    def hut(K, r, h=11):
        return [K.tarp(r * 1.7, r * 1.7, h * 0.9, 0, 0, 8), box(r * 0.5, h * 0.4, r * 0.4, r * 0.3, 0, -r, K.a, rot=20), lit(1.2, -r * 0.3, h * 0.4, -r, K.g)]

    def base(K, r):
        return [plt([(-r, -r * 0.6), (r * 0.2, -r), (r, -r * 0.3), (r * 0.7, r * 0.8), (-r * 0.5, r)], 2, y=1, c=K.d), row(3, r * 0.5, lambda z, i: box(r * 1.5, 1.4, r * 0.36, 0, 1.4, z, K.a if i % 2 else K.l, rot=[4, -5, 2][i]))]

    def mast(K, h):
        return [beam(-2, 0, 1, 1, h, 0, 1.8, K.a), beam(1, h * 0.8, 0, h * 0.24, h * 0.9, -3, 1.2, K.l), plt([(0, 0), (h * 0.2, -2), (h * 0.24, 4), (3, 6)], 0.7, 1, h * 0.78, 0, K.b, s="plain"), both(beam(h * 0.2, 0, 5, 0.5, h * 0.8, 0, 0.6, K.d)), lit(1.4, h * 0.24, h * 0.8, -3, K.g)]

    def tank(K, r):
        return [row(3, r * 0.6, lambda x, i: can(r * 0.3, r * 1.7 - i % 2 * 4, x, r * 0.32, i * 2 - 2, [K.a, K.l, K.b][i], seg=9)), row(2, r * 0.6, lambda x, i: can(r * 0.3, r * 1.5, x, r * 0.84, 0, [K.b, K.a][i], seg=9)), row(2, r * 0.8, lambda z, i: box(r * 2, r * 1.2, 1, 0, 0, z, K.d))]

    def dish(K, r):
        return [plt([(-r, 0), (-r * 0.4, -r * 0.8), (r * 0.6, -r * 0.7), (r, r * 0.2), (r * 0.2, r * 0.8), (-r * 0.6, r * 0.6)], 1, c=K.l, pitch=26, s="plain"), beam(-r * 0.8, 0, 0, r * 0.8, 2, 0, 1, K.a), beam(0, 4, -r * 0.6, 0, -3, r * 0.6, 1, K.a), lit(1.3, 0, 5, 0, K.w)]

    def arm(K, l):
        return [beam(-l / 2, -1, 0, l / 2, 1, 1, 1.6, K.a), row(3, l * 0.3, lambda x, i: [cyl(0.4, 4, x, -5, 0, K.d, seg=5), [box(3, 3, 3, x, -7, 0, K.l, rot=20), sph(2, x, -6, 0, K.b, seg=8), box(4, 2, 2.4, x, -7, 0, K.a)][i]])]

    def rim(K, r):
        return around(9, r, lambda x, z, a: [[box(5, 5, 5, x, 0, z, K.a, rot=a + 20), cyl(2.6, 5, x, 0, z, K.b, seg=8), box(r * 0.5, 3, 2.4, x, 0, z, K.l, rot=a + 8)][int(a / 40) % 3]])

    def gun(K):
        return [box(8, 4, 8, z=2, c=K.a, rot=8), K.tarp(12, 10, 7, 0, 4), tube(1.7, 18, 0, 3.4, -8, K.d), box(1, 1, 7, 2.4, 4, -4, K.l), lit(1, 4, 5, -2, K.g)]

    def cargo(K, s):
        return [box(s * 0.5, s * 0.4, s * 0.6, -s * 0.1, 0, 0, K.a, rot=14), cyl(s * 0.2, s * 0.5, s * 0.3, 0, s * 0.16, K.b, seg=8), plt([(-s * 0.3, -s * 0.3), (s * 0.2, -s * 0.4), (s * 0.3, s * 0.3), (-s * 0.24, s * 0.36)], 0.8, -s * 0.1, s * 0.44, 0, K.c, s="plain")]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, -d * 0.4), (w * 0.4, -d * 0.5), (w * 0.5, d * 0.3), (0, d * 0.5), (-w * 0.44, d * 0.4)], 0.9, c=K.c, s="plain"), plt([(-w * 0.2, -d * 0.2), (w * 0.1, -d * 0.24), (w * 0.12, d * 0.1), (-w * 0.16, d * 0.12)], 1, y=0.6, c=K.b, s="plain")]

    def lamp(K, h):
        return [beam(-1, 0, 0, 1, h, 0, 1.2, K.a), beam(1, h, 0, 4, h - 1, -1, 0.8, K.a), cyl(1.8, 3, 4, h - 5, -1, K.d, seg=6), sph(1.9, 4, h - 2, -1, K.g, 1, seg=8)]

    def wall(K, l):
        return [row(5, l * 0.2, lambda x, i: box(l * 0.18, 4 + i * 3 % 4, 2, x, 0, i % 2 - 0.5, [K.a, K.l, K.c, K.a, K.b][i], rot=[4, -6, 3, 8, -4][i]))]


def sg_boatmarket(K, R):
    return [K.boat(26, 11, 9, -15, 9, 3, 12), K.boat(28, 12, 10, 14, 8, 3, -8, K.b), K.boat(22, 10, 8, 0, -18, 3, 84, K.l), K.tarp(22, 20, 14, 0, 3, 0, None, 7), row(3, 8, lambda x, i: at(K.cargo(7), x, 2, rot=i * 40)), lit(1.5, 0, 9, -8, K.g), lit(1.4, -12, 10, -6, K.g)]


def sg_ropeway(K, R):   # goods go over the gorge on a rope
    return [at(K.mast(26), -18, 12), at(K.mast(22), 18, -12, rot=180), beam(-18, 23, 12, 18, 20, -12, 0.8, K.l), row(3, 11, lambda q, i: [box(5, 4, 6, q, 15, -q * 0.67, [K.a, K.b, K.l][i], rot=30), beam(q, 21, -q * 0.67, q, 18, -q * 0.67, 0.5, K.d)]), at(K.base(8), -18, 12), at(K.base(8), 18, -12), box(15, 0.8, 50, c="#141614", rot=-34)]


def sg_camouflage(K, R):   # one big net; what is under it shows only at the edge
    return [plt([(-26, -14), (-8, -25), (14, -22), (27, -4), (20, 19), (-4, 26), (-24, 15)], 1, y=11, c=K.c, s="plain"), plt([(-12, -13), (4, -15), (9, -2), (-6, 5)], 1, y=11.8, c=K.b, s="plain"), plt([(2, 4), (16, 0), (15, 13), (4, 16)], 1, y=11.8, c="#6a7048", s="plain"), around(7, 25, lambda x, z, a: cyl(1, 11, x, 0, z, K.d, seg=5)), hul(30, 9, 8, 14, 4, -13, K.l, shape="needle", rot=-40), at(K.cargo(9), -20, 18), lit(1.4, -23, 5, -8, K.g)]


# ---------------------------------------------------------------------------------------------------- the wall
@world
class Wl(Kit):
    """The wall across the gate: concrete teeth, rebar sticking out, moulds and shuttering, everything as thick as it is long."""
    c, d, l, a, b, g, w = "#7c7a78", "#3c3a3c", "#a09c96", "#c0702c", "#5e5a58", "#ffe0a0", "#ff4030"

    def tooth(K, w, h, d, x=0, z=0, rot=0, c=None):
        """A block of the wall: a foot, a leaning face, iron sticking out on top."""
        return at([box(w, h * 0.3, d, c=K.b), box(w * 0.9, h * 0.7, d * 0.6, y=h * 0.3, z=d * 0.1, c=c or K.c, t=0.12), row(3, w * 0.26, lambda q, i: cyl(0.6, 4, q, h, d * 0.1, K.a, seg=5))], x, z, rot=rot)

    def house(K, w, d, h=14):
        return [K.tooth(w * 0.9, h, d * 0.36, 0, d * 0.28), K.tooth(d * 0.46, h * 0.8, w * 0.3, -w * 0.32, -d * 0.16, -90), K.tooth(d * 0.46, h * 0.8, w * 0.3, w * 0.32, -d * 0.16, 90), box(w * 0.4, h * 0.4, d * 0.4, z=-d * 0.14, c=K.d), box(w * 0.24, 1, 1.6, y=h * 0.4, z=-d * 0.24, c=K.g, e=0.7)]

    def hut(K, r, h=12):
        return [box(r * 1.8, h * 0.3, r * 1.8, c=K.b), box(r * 1.4, h * 0.6, r * 1.4, y=h * 0.2, c=K.c, t=0.24), box(r * 0.7, 1.4, r * 0.3, y=h * 0.5, z=-r * 0.7, c=K.g, e=0.6), around(4, r * 0.6, lambda x, z, a: cyl(0.6, 3, x, h * 0.8, z, K.a, seg=5), 45)]

    def base(K, r):
        return [cyl(r, 3, c=K.b, seg=4), box(r * 1.1, 1.4, r * 1.1, y=2.4, c=K.c), around(4, r * 0.86, lambda x, z, a: cyl(0.7, 6, x, 0, z, K.a, seg=5), 90)]

    def mast(K, h):
        return [box(7, h * 0.4, 7, c=K.c, t=0.3), both(cyl(0.7, h * 0.7, 1.6, h * 0.3, 1.6, K.a, seg=5)), both(cyl(0.7, h * 0.6, 1.6, h * 0.3, -1.6, K.a, seg=5)), row(3, h * 0.16, lambda y, i: box(5, 0.8, 5, 0, h * 0.6 + y, 0, K.b)), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 0.94, r * 0.8, c=K.b, r2=r * 0.8, seg=8), cyl(r * 0.66, 0.8, y=r * 0.8, c="#5a5650", seg=8), box(r * 0.3, 2, r * 1.7, y=r * 0.8, c=K.a, rot=30), can(r * 0.26, r * 0.6, 0, r, 0, K.l, rot=30, seg=8)]

    def dish(K, r):
        return [box(r * 1.6, 3, r * 1.2, c=K.c, pitch=22, t=0.2), box(r * 1.1, 1, r * 0.7, y=1.6, c=K.d, pitch=22), both(cyl(0.6, 5, r * 0.6, 0, 0, K.a, seg=5))]

    def arm(K, l):
        return [box(l, 3, 3, y=-1.5, c=K.c), both(row(2, 1.8, lambda z, i: can(0.5, 5, l * 0.5, 0, z, K.a, rot=90, seg=5))), row(3, l * 0.34, lambda x, i: box(1.4, 4, 4, x, -2, 0, K.b))]

    def rim(K, r):
        return around(8, r, lambda x, z, a: box(r * 0.42, 5, r * 0.26, x, 0, z, K.c if int(a) % 90 else K.b, rot=a, t=0.4))

    def gun(K):
        return [box(12, 6, 12, z=2, c=K.c, t=0.24), box(8, 3, 1.4, y=3, z=-3.6, c=K.d), tube(2.4, 14, 0, 4, -9, K.d), both(cyl(0.6, 4, 3, 6, 5, K.a, seg=5)), lit(1, 0, 6.8, 2, K.w)]

    def cargo(K, s):   # a tetrapod
        return [around(3, s * 0.3, lambda x, z, a: con(s * 0.17, s * 0.6, x, s * 0.12, z, K.l, r2=s * 0.11, rot=a)), con(s * 0.17, s * 0.6, 0, s * 0.4, 0, K.c, r2=s * 0.11, pitch=90)]

    def sheet(K, w, d):   # shuttering
        return [box(w, 1, d, c=K.a), row(4, w * 0.27, lambda x, i: box(1.2, 1.8, d, x, 0, 0, "#7a4a24")), box(w, 1.8, 1.2, c="#7a4a24")]

    def lamp(K, h):
        return [box(5, 3, 5, c=K.b, t=0.3), box(1.4, h, 1.4, c=K.a), box(6, 2.4, 3, y=h, c=K.d), both(lit(1.3, 1.8, h + 1.4, -1.8, K.g))]

    def wall(K, l):
        return [row(3, l * 0.34, lambda x, i: box(l * 0.3, 7, 5, x, 0, 0, K.c if i % 2 else K.l, t=0.4))]


def wl_footing(K, R):
    return [box(54, 4, 54, c=K.b), box(42, 0.8, 42, y=4, c="#24201e"), row(5, 9, lambda x, i: row(4, 11, lambda z, j: cyl(0.8, 9 + (i + j) % 3 * 2, x, 4, z, K.a, seg=5))), box(26, 9, 18, 5, 4, 9, K.c), box(27, 10, 2, 5, 4, -0.6, "#8a5428"), at(K.tank(8), -13, -13, 4), lit(1.4, 22, 7, -22, K.g)]


def wl_mould(K, R):
    return [both(box(3, 18, 44, 14, 0, 0, K.a)), both(row(4, 11, lambda z, i: beam(16, 14, z, 25, 0, z, 1.8, K.b))), box(25, 15, 40, c=K.l), row(4, 10, lambda z, i: box(31, 1.4, 1.4, 0, 18, z, K.d)), row(3, 12, lambda z, i: cyl(0.7, 21, 0, 0, z, "#8a5428", seg=5)), box(8, 6, 8, -4, 19, 15, K.c)]


def wl_plating(K, R):   # a finished piece, armour going on
    return [K.tooth(46, 20, 26, 0, 6), row(4, 11, lambda x, i: box(10, 10, 1.6, x, 5 + i % 2 * 3, -7 - i % 2, K.l if i % 2 else K.a, pitch=-22)), box(46, 1.2, 9, y=9, z=-16, c=K.d), both(box(1.4, 9, 1.4, 21, 0, -19, K.b)), at(K.sheet(13, 11), -9, -15, 11, rot=20), row(4, 11, lambda x, i: lit(1.1, x, 12, -20, K.g))]


# ---------------------------------------------------------------------------------------------------- the frost quarry
@world
class Fz(Kit):
    """The frost craters: cut blocks of ice set up as walls, tents of canvas between, saw frames, cinders strewn on the paths."""
    c, d, l, a, b, g, w = "#7fa0b4", "#3a3838", "#a8c4d0", "#a85a34", "#6a5c54", "#ffd090", "#ff6040"

    def ice(K, w, h, d, x=0, z=0, y=0, rot=0, c=None):
        return at([box(w, h, d, 0, 0, 0, c or K.c, s="crystal"), box(w * 0.9, 0.6, d * 0.12, 0, h, -d * 0.2, K.l, rot=6)], x, z, y, rot=rot)

    def canvas(K, r, h, x=0, z=0, y=0, rot=0, c=None):
        return at([cyl(r * 1.3, h, c=c or K.b, seg=4, rot=45, r2=r * 0.14), box(r * 0.3, h * 0.4, 1, z=-r * 0.76, c=K.g, e=0.5), cyl(0.7, 4, y=h - 1, c=K.d, seg=5)], x, z, y, rot=rot)

    def house(K, w, d, h=12):
        return [cyl(min(w, d) * 0.5, 1, c=K.d, seg=8), K.ice(w * 0.9, h * 0.5, d * 0.16, 0, d * 0.38), K.ice(w * 0.16, h * 0.7, d * 0.6, -w * 0.38, 0, 0, 4), K.ice(w * 0.16, h * 0.4, d * 0.5, w * 0.38, d * 0.04, 0, -5), K.canvas(w * 0.22, h, -w * 0.1, d * 0.08), K.canvas(w * 0.16, h * 0.8, w * 0.18, -d * 0.12, 0, 20, K.a), lit(1.4, 0, 4, -d * 0.36, K.g)]

    def hut(K, r, h=12):
        return [K.canvas(r * 0.86, h, 0, 0, 0, 10), around(3, r * 0.94, lambda x, z, a: K.ice(r * 0.7, h * 0.3, 2.4, x, z, 0, a), 90, 180)]

    def base(K, r):
        return [around(4, r * 0.5, lambda x, z, a: K.ice(r * 0.9, 2.6, r * 0.9, x, z, 0, a), 45), cyl(r * 0.4, 1, y=2.6, c=K.d, seg=8)]

    def mast(K, h):
        return [row(4, h * 0.13, lambda y, i: at(box(7 - i, h * 0.13, 7 - i, c=K.c if i % 2 else K.l, s="crystal"), 0, 0, h * 0.135 + y, rot=i * 20)), cyl(1, h * 0.6, y=h * 0.45, c=K.b, seg=5), box(h * 0.3, 1.2, 1.2, y=h * 0.86, c=K.a), K.top(h + 1.6)]

    def tank(K, r):
        return [around(6, r * 0.8, lambda x, z, a: K.ice(r * 0.8, r * 0.8, r * 0.3, x, z, 0, a, K.c if int(a) % 120 else K.l)), cyl(r * 0.7, r * 0.5, c="#4a6a78", seg=8), sph(2, 0, r * 0.6, 0, K.g, 0.6, seg=8)]

    def dish(K, r):
        return [plt(ngon(8, r), 1.6, c=K.l, pitch=22, s="crystal"), box(r * 1.5, 1, 1.4, y=1.4, c=K.b, pitch=22), box(1.4, 1, r * 1.5, y=1.4, c=K.b, pitch=22)]

    def arm(K, l):
        return [box(l, 1.6, 1.6, c=K.b), row(3, l * 0.3, lambda x, i: [cyl(0.4, 3, x, -4, 0, K.d, seg=5), box(4, 3.4, 4, x, -7, 0, K.c if i % 2 else K.l, s="crystal", rot=i * 20)])]

    def rim(K, r):
        return around(9, r, lambda x, z, a: box(r * 0.5, 3 + int(a) % 4, r * 0.18, x, 0, z, K.c if int(a) % 120 else K.l, rot=a + (int(a) % 3 - 1) * 4, s="crystal"))

    def gun(K):
        return [K.ice(11, 5, 5, 0, -2), box(7, 4, 9, z=3, c=K.b), tube(1.8, 17, 0, 5, -8, K.d), beam(-4, 4, 6, 4, 4, 6, 1.4, K.a), lit(1.1, 2, 5.6, 4, K.g)]

    def cargo(K, s):
        return [box(s * 0.44, s * 0.4, s * 0.44, -s * 0.16, 0, 0, K.c, s="crystal", rot=8), box(s * 0.4, s * 0.36, s * 0.4, s * 0.24, 0, s * 0.14, K.l, s="crystal", rot=-14), box(s * 0.36, s * 0.3, s * 0.36, 0, s * 0.4, 0, K.c, s="crystal", rot=30)]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, -d * 0.5), (w * 0.5, -d * 0.46), (w * 0.46, d * 0.5), (-w * 0.46, d * 0.44)], 0.9, c=K.b, s="plain"), box(w * 1.06, 1, 1, c=K.d), box(w * 0.3, 0.8, d * 0.3, w * 0.2, 0.6, d * 0.1, K.a)]

    def lamp(K, h):
        return [box(5, 4, 5, c=K.c, s="crystal", rot=20), cyl(0.9, h, c=K.b, seg=5), box(3, 3.4, 3, y=h, c=K.g, e=0.9), cyl(3, 1.6, y=h + 3.4, c=K.d, seg=4, rot=45, r2=0.4)]

    def wall(K, l):
        return [row(4, l * 0.25, lambda x, i: box(l * 0.23, 4 + i % 2 * 2, 4, x, 0, 0, K.c if i % 2 else K.l, s="crystal", rot=i * 3 - 4))]


def fz_icequarry(K, R):   # steps sawn into the ice
    return [box(56, 3, 54, c=K.c, s="crystal"), row(4, 1, lambda q, i: box(44 - i * 10, 3, 14, -4 + i * 4, 3 + i * 3, 18 - i * 5, [K.l, K.c][i % 2], s="crystal")), row(4, 11, lambda x, i: box(1, 0.6, 26, x, 3, -12, K.d)), both(beam(20, 3, -22, 17, 17, -10, 1.8, K.b)), box(38, 2, 2, y=17, z=-10, c=K.b), box(34, 7, 0.8, y=8, z=-10, c="#8a8a8c"), row(2, 9, lambda x, i: K.ice(7, 7, 7, x + 14, -22 + i * 5, 3, i * 30)), lit(1.4, 0, 20, -10, K.g)]


def fz_columnhall(K, R):
    return [around(7, 18, lambda x, z, a: [cyl(4, 17 + int(a) % 5, x, 0, z, K.c if int(a) % 3 else K.l, seg=6, s="crystal")]), K.canvas(17, 17, 0, 0, 6, 0), cyl(22, 1.4, c=K.d, seg=8)]


def fz_warmpit(K, R):
    return [around(10, 20, lambda x, z, a: K.ice(12, 5 + int(a) % 5, 5, x, z, 0, a)), cyl(16, 1, c=K.d, seg=9), sph(4, y=2, c="#ff8a40", e=0.7), around(5, 9.4, lambda x, z, a: box(6, 2.4, 2.4, x, 1, z, K.b, rot=a)), beam(-14, 6, 0, 0, 20, 0, 1.2, K.b), beam(12, 6, 8, 0, 20, 0, 1.2, K.b), beam(4, 6, -14, 0, 20, 0, 1.2, K.b), cyl(3, 3, y=12, c=K.a, seg=8)]


# ---------------------------------------------------------------------------------------------------- the claims office
@world
class Cl(Kit):
    """The claims office: lockers and pigeonholes, slips of paper pinned down, ribbons in colours that say who owes."""
    c, d, l, a, b, g, w = "#5a4c70", "#282238", "#a89cb8", "#b8586a", "#3f6a6a", "#ffd8a0", "#c080ff"

    def lockers(K, w, d, h, n, x=0, z=0, rot=0, c=None):
        """A row of doors, some open."""
        return at([box(w, h, d, c=c or K.c), row(n, w / n, lambda q, i: [box(w / n * 0.8, 0.8, d * 0.76, q, h, 0, K.d if (i * 7 + n) % 3 else "#a08458", 0 if (i * 7 + n) % 3 else 0.25)])], x, z, rot=rot)

    def slip(K, s, x=0, y=0, z=0, rot=0, c=None):
        """A slip of paper with a ribbon."""
        return at([box(s * 0.7, 0.7, s, c=c or K.l, s="plain"), box(s * 0.16, 0.7, s, -s * 0.2, 0.6, 0, K.a, s="plain"), row(2, s * 0.24, lambda z_, i: box(s * 0.3, 0.6, 0.8, s * 0.1, 0.6, z_, K.d))], x, z, y, rot=rot)

    def house(K, w, d, h=14):
        return [K.lockers(w * 0.92, d * 0.24, h, 6, 0, d * 0.34), K.lockers(d * 0.6, w * 0.2, h * 0.8, 4, -w * 0.36, -d * 0.12, 90, K.b), K.lockers(d * 0.6, w * 0.2, h * 0.6, 4, w * 0.36, -d * 0.12, 90), box(w * 0.5, 2, d * 0.58, z=-d * 0.1, c=K.d), K.slip(w * 0.26, -w * 0.02, 2.4, -d * 0.12, 14), box(w * 0.5, 4, 3, y=0, z=-d * 0.42, c=K.a), lit(1.4, w * 0.16, 5, -d * 0.24, K.g)]

    def hut(K, r, h=13):
        return [K.lockers(r * 1.7, r * 1.4, h * 0.8, 3), box(r * 1.9, 1, r * 0.5, y=h * 0.7, z=-r * 0.8, c=K.a), K.slip(r * 0.7, 0, h * 0.8 + 1, r * 0.2, 20)]

    def base(K, r):
        return [box(r * 1.7, 2.4, r * 1.7, c=K.d), row(2, r * 0.8, lambda x, i: row(2, r * 0.8, lambda z, j: box(r * 0.66, 0.9, r * 0.66, x, 2.3, z, K.c if (i + j) % 2 else K.b)))]

    def mast(K, h):
        return [box(3, h, 3, c=K.c), row(4, h * 0.18, lambda y, i: at(K.slip(h * 0.16, h * 0.08, 0, 0), 0, 0, h * 0.4 + y, rot=i * 90)), K.top(h + 1)]

    def tank(K, r):   # an inkwell
        return [cyl(r * 0.9, r * 0.8, c=K.b, r2=r * 0.6, seg=8), cyl(r * 0.5, 2, y=r * 0.8, c=K.l, seg=8), cyl(r * 0.4, 0.8, y=r * 0.8 + 1.8, c="#141020", seg=8), beam(0, r, 0, r * 0.8, r * 2, r * 0.6, 1.4, K.a)]

    def dish(K, r):
        return [box(r * 1.6, 1.2, r * 1.6, c=K.c, pitch=22), row(2, r * 0.76, lambda x, i: row(2, r * 0.7, lambda z, j: box(r * 0.6, 1, r * 0.56, x, 1.4 - z * 0.4, z, K.d if (i + j) % 2 else "#a08458", 0 if (i + j) % 2 else 0.2, pitch=22)))]

    def arm(K, l):
        return [box(l, 1.4, 1.4, c=K.l), row(5, l * 0.19, lambda x, i: box(l * 0.12, 0.8, 5, x, -1.4, 1, [K.a, K.l, K.b, K.a, K.l][i], roll=6, s="plain"))]

    def rim(K, r):
        return around(4, r, lambda x, z, a: [K.lockers(r * 1.0, r * 0.24, 4, 4, x, z, a, K.c if int(a) % 180 else K.b)])

    def gun(K):
        return [K.lockers(11, 9, 5, 3, 0, 2), tube(1.4, 16, 2.6, 3.4, -10, K.b, m=1), box(9, 2, 3, y=2, z=-4, c=K.a), lit(1, 0, 6.4, 2, K.g)]

    def cargo(K, s):
        return [box(s * 0.7, s * 0.4, s * 0.5, c=K.b), row(3, s * 0.2, lambda x, i: box(s * 0.14, s * 0.5, s * 0.4, x, 0, 0, [K.l, K.a, K.l][i], rot=i * 3))]

    def sheet(K, w, d):
        return [box(w, 0.8, d, c=K.l, s="plain"), box(w * 0.14, 0.7, d, -w * 0.34, 0.6, 0, K.a, s="plain"), row(4, d * 0.2, lambda z, i: box(w * (0.5 - i % 2 * 0.14), 0.6, 0.8, w * 0.08, 0.7, z, K.d))]

    def lamp(K, h):
        return [box(4, 2, 4, c=K.d), box(1.2, h, 1.2, c=K.l), beam(0, h, 0, 0, h + 2, -4, 1, K.l), box(5, 1.4, 5, 0, h, -5, K.b, t=0.4), lit(1.5, 0, h + 1.8, -5, K.g)]

    def wall(K, l):
        return [K.lockers(l, 3.4, 6, 5)]


def cl_pigeonholes(K, R):
    return [box(54, 20, 14, z=16, c=K.c), row(7, 7.4, lambda x, i: row(2, 5.4, lambda z, j: box(5.4, 0.8, 4, x, 20, z + 16, [K.d, K.l, K.a, K.d][(i * 3 + j) % 4]))), box(54, 2, 34, z=-8, c=K.d), row(5, 9, lambda x, i: K.slip(8, x, 2.4, -6 - i * 5 % 13, i * 37)), both(box(3, 12, 30, 25, 0, -8, K.b)), row(3, 16, lambda x, i: lit(1.3, x, 3, -22, K.g))]


def cl_queue(K, R):   # rails that lead to and fro before one small window
    return [box(44, 1.4, 48, c=K.d), row(5, 8, lambda z, i: [box(32, 3, 1.4, (i % 2) * 8 - 4, 1, z - 5, K.a), both(cyl(1.2, 5, 14, 1, z - 5, K.l, seg=6))]), box(26, 12, 10, z=20, c=K.c), box(8, 1, 1.4, y=12, z=15, c=K.g, e=0.8), K.slip(9, 0, 12.4, 21, 90)]


def cl_mirrorfile(K, R):
    return [K.base(20), around(6, 12, lambda x, z, a: [box(11, 17, 1.4, x, 3, z, "#8a90b4", rot=a + 26), box(12, 1, 2.4, x, 20, z, K.l if int(a) % 120 else K.a, rot=a + 26)]), cyl(3, 13, y=3, c=K.b, seg=8), sph(3, y=17, c=K.g, e=0.7)]


# ---------------------------------------------------------------------------------------------------- the appeal garden
@world
class Ag(Kit):
    """The appeal garden: hedges cut to right angles, benches facing each other, white pots; law as a park."""
    c, d, l, a, b, g, w = "#a09a90", "#5c5850", "#bcb6ac", "#4c6e48", "#80583c", "#ffe8b0", "#ff6060"

    def hedge(K, w, d, h, x=0, z=0, rot=0):
        return at([box(w, h, d, c=K.a), box(w * 0.9, 0.7, d * 0.7, y=h, c="#5e8054")], x, z, rot=rot)

    def pot(K, r, x=0, z=0, y=0, tree=True):
        return [cyl(r * 0.7, r * 1.1, x, y, z, K.l, r2=r, seg=10), cyl(r * 0.84, 0.7, x, y + r * 1.1, z, K.d, seg=10)] + ([sph(r * 0.9, x, y + r * 1.9, z, K.a)] if tree else [])

    def bench(K, l, x=0, z=0, rot=0):
        return at([box(l, 2, 3, y=1, c=K.b), box(l, 3, 1, y=2, z=1.8, c=K.b), both(box(1.4, 2.4, 3, l * 0.4, 0, 0, K.l))], x, z, rot=rot)

    def house(K, w, d, h=14):
        return [K.hedge(w * 0.96, d * 0.1, 5, 0, d * 0.44), both(K.hedge(w * 0.1, d * 0.8, 5, w * 0.43, -d * 0.02)), box(w * 0.5, h * 0.7, d * 0.36, z=d * 0.18, c=K.c), box(w * 0.56, 1.6, d * 0.42, y=h * 0.7, z=d * 0.18, c=K.l), box(w * 0.26, h * 0.3, d * 0.2, y=h * 0.8, z=d * 0.18, c=K.b), both(K.pot(w * 0.08, w * 0.2, -d * 0.26)), K.bench(w * 0.2, 0, -d * 0.1), both(lit(1.2, w * 0.12, h * 0.5, -d * 0.02, K.g))]

    def hut(K, r, h=12):
        return [box(r * 1.3, h * 0.7, r * 1.3, c=K.c), box(r * 1.6, 1.4, r * 1.6, y=h * 0.7, c=K.l), sph(r * 0.4, y=h * 0.86, c=K.a), around(4, r * 0.96, lambda x, z, a: K.hedge(r * 0.6, 2, 3.4, x, z, a), 45), lit(1.1, 0, h * 0.4, -r * 0.7, K.g)]

    def base(K, r):
        return [box(r * 1.8, 1.8, r * 1.8, c=K.c), box(r * 1.3, 1.4, r * 1.3, y=1.6, c=K.l), around(4, r * 0.8, lambda x, z, a: K.hedge(r * 0.8, 2.4, 3.4, x, z, a))]

    def mast(K, h):
        return [K.pot(5, 0, 0, 0, False), cyl(1.4, h, c=K.l, seg=8), row(3, h * 0.2, lambda y, i: sph(h * (0.15 - i * 0.03), 0, h * 0.4 + y, 0, K.a, seg=9)), sph(2, y=h + 1, c=K.w, e=0.8, seg=8)]

    def tank(K, r):
        return [box(r * 1.8, r * 0.4, r * 1.8, c=K.l), box(r * 1.4, 0.7, r * 1.4, y=r * 0.4, c="#4a7a88", e=0.12), cyl(r * 0.3, r * 0.9, c=K.c, seg=8), sph(r * 0.24, y=r, c=K.b, seg=8), around(4, r * 1.0, lambda x, z, a: K.pot(r * 0.2, x, z), 45)]

    def dish(K, r):
        return [cyl(r, 1.4, c=K.l, pitch=22), tor(r * 0.7, 1, y=1, c=K.a, pitch=22), cyl(r * 0.3, 1, y=1.2, c=K.b, pitch=22, seg=8)]

    def arm(K, l):
        return [box(l, 1.6, 2, c=K.b), row(4, l * 0.25, lambda x, i: sph(0, x, 1.6, 0, K.a, rx=l * 0.1, ry=1.6, rz=2.4, seg=9))]

    def rim(K, r):
        return around(4, r, lambda x, z, a: [K.hedge(r * 1.2, 3, 4, x, z, a), at(K.pot(r * 0.13, 0, 0), x - z * 0.8, z + x * 0.8)])

    def gun(K):
        return [box(10, 5, 9, z=2, c=K.c), K.hedge(12, 3, 4, 0, -3), tube(1.7, 16, 0, 5, -9, K.d), K.pot(2.4, 0, 3, 5, False), lit(1.1, 0, 9, 3, K.w)]

    def cargo(K, s):
        return K.pot(s * 0.32)

    def sheet(K, w, d):
        return [box(w, 1, d, c=K.d), row(3, w * 0.33, lambda x, i: box(w * 0.22, 1.6, d * 0.8, x, 0, 0, K.a if i % 2 else "#8a6a7a"))]

    def lamp(K, h):
        return [cyl(3, 2, c=K.l, seg=8), cyl(1, h, c=K.d, seg=8), sph(2.4, y=h + 1, c=K.g, e=0.8, seg=8), cyl(3, 1, y=h - 1, c=K.d, seg=8)]

    def wall(K, l):
        return [K.hedge(l, 4, 6), both(box(3, 7, 5, l * 0.48, 0, 0, K.l))]


def ag_maze(K, R):   # a maze of hedges, the judge's chair in its middle
    return [box(52, 1, 52, c="#8a8270"), around(4, 24, lambda x, z, a: K.hedge(37, 3, 6, x + z * 0.2, z - x * 0.2, a)), around(4, 16, lambda x, z, a: K.hedge(24, 3, 6, x - z * 0.2, z + x * 0.2, a)), around(2, 8, lambda x, z, a: K.hedge(13, 3, 6, x, z, a), 90), box(6, 5, 6, c=K.l), box(6, 9, 2, z=3, c=K.b), lit(1.4, 0, 6, 0, K.g)]


def ag_facingbenches(K, R):
    return [cyl(23, 1.4, c=K.c), both(K.bench(26, 9, 0, 90)), both(K.bench(30, 16, 0, 90)), box(3, 0.8, 38, y=1.4, c="#8a4a44"), K.hedge(26, 4, 6, 0, 21), box(9, 9, 5, z=15, c=K.l), sph(2.4, 0, 11, 15, K.g, 0.7, seg=8), both(K.pot(4, 12, -19))]


def ag_potcourt(K, R):
    return [box(42, 1.6, 42, c=K.c), row(3, 14, lambda x, i: row(3, 14, lambda z, j: K.pot(5 if (i, j) != (1, 1) else 7.4, x, z, 1.4, (i + j) % 2 == 0))), lit(1.4, 0, 3, -23, K.g)]


# ---------------------------------------------------------------------------------------------------- the aurora moor
@world
class Hp(Kit):
    """The aurora moor: harps that take the light out of the sky, sledges with sails, low peat houses under hides."""
    c, d, l, a, b, g, w = "#50706a", "#28343c", "#90a8a4", "#8a4f8a", "#6a5a48", "#80ffc0", "#d080ff"

    def harp(K, r, h, x=0, z=0, y=0, rot=0, n=5):
        """A bow with strings of light."""
        return at([beam(-r, 0, 0, -r * 0.2, h, 0, 1.6, K.b), beam(-r * 0.2, h, 0, r, h * 0.4, 0, 1.6, K.b), row(n, r * 1.3 / n, lambda q, i: beam(q + r * 0.1, h * (0.74 - i * 0.07), 0, q + r * 0.1, 1, r * 0.7, 0.6, K.g, 0.7))], x, z, y, rot=rot)

    def hide(K, w, d, h, x=0, z=0, rot=0, c=None):
        """A low house under hides, stones on its hem."""
        return at([plt([(-w * 0.5, -d * 0.3), (-w * 0.2, -d * 0.5), (w * 0.3, -d * 0.46), (w * 0.5, 0), (w * 0.34, d * 0.5), (-w * 0.3, d * 0.44)], 2, y=1, c=K.d), sph(0, c=c or K.c, rx=w * 0.42, ry=h, rz=d * 0.42), row(2, w * 0.3, lambda q, i: beam(q - w * 0.1, h * 0.4, -d * 0.36, -q * 0.6, h * 1.1, d * 0.1, 1, K.l)), cyl(1.6, 2, y=h * 0.9, c=K.d, seg=6)], x, z, rot=rot)

    def house(K, w, d, h=12):
        return [K.hide(w * 0.6, d * 0.7, h * 0.8, -w * 0.18, d * 0.1), K.hide(w * 0.42, d * 0.42, h * 0.6, w * 0.26, -d * 0.2, 40, K.a), K.harp(w * 0.2, h * 1.5, w * 0.2, d * 0.24, 0, 20), lit(1.4, -w * 0.18, h * 0.3, -d * 0.24, K.g)]

    def hut(K, r, h=11):
        return [K.hide(r * 2, r * 2, h * 0.8), lit(1.2, 0, h * 0.3, -r * 0.9, K.g)]

    def base(K, r):
        return [plt([(-r, 0), (-r * 0.6, -r * 0.8), (r * 0.4, -r), (r, -r * 0.2), (r * 0.7, r * 0.8), (-r * 0.4, r)], 2.6, y=1.3, c=K.d), tor(r * 0.7, 0.9, y=2.8, c=K.b, seg=9), around(5, r * 0.86, lambda x, z, a: sph(r * 0.13, x, 2.4, z, K.l, seg=8))]

    def mast(K, h):
        return [beam(0, 0, 0, 0, h, 0, 1.6, K.b), beam(-h * 0.2, h * 0.9, 0, h * 0.16, h, 0, 1.2, K.b), row(3, h * 0.12, lambda x, i: beam(x, h * 0.93, 0, x * 0.4, h * 0.1, -h * 0.16, 0.6, K.g, 0.7)), K.top(h + 1.4)]

    def tank(K, r):
        return [cyl(r * 0.8, r * 0.7, c=K.b, seg=9, r2=r * 0.94), sph(0, y=r * 0.7, c=K.c, rx=r * 0.8, ry=r * 0.4, rz=r * 0.8), tor(r * 0.94, 1.2, y=r * 0.6, c=K.l, seg=9), beam(0, r, 0, r * 0.4, r * 1.7, 0, 1.4, K.a)]

    def dish(K, r):
        return [tor(r * 0.94, 1.3, c=K.b, pitch=26), row(5, r * 0.34, lambda x, i: box(0.7, 0.7, r * (1.8 - abs(i - 2) * 0.3), x, 0, 0, K.g, 0.6, pitch=26)), sph(1.6, c=K.w, e=0.6, seg=8)]

    def arm(K, l):
        return [can(1.2, l, c=K.b, rot=90, seg=6), row(4, l * 0.22, lambda x, i: plt([(-2, 0), (2, 0), (1, 7), (-1, 7)], 0.7, x, -1, 0, K.a if i % 2 else K.c, s="plain"))]

    def rim(K, r):
        return around(8, r, lambda x, z, a: [sph(0, x, 0, z, K.l, rx=3, ry=3, rz=3.4, seg=8), beam(x, 2, z, x * 0.96, 9, z * 0.96, 0.8, K.g if int(a) % 90 else K.b, 0.6 if int(a) % 90 else 0)])

    def gun(K):
        return [K.hide(13, 13, 6, 0, 3), both(beam(6, 4, 4, 2, 6, -8, 1.2, K.b)), tube(1.3, 16, 0, 5, -8, K.d), beam(-5, 6, -4, 5, 6, -4, 0.7, K.g, 0.8), sph(1.7, 0, 5, -15, K.g, 0.8, seg=8)]

    def cargo(K, s):   # a sledge
        return [both(box(0.9, 1, s, s * 0.24, 0, 0, K.b)), sph(0, y=s * 0.26, c=K.a, rx=s * 0.26, ry=s * 0.2, rz=s * 0.38, seg=9), row(2, s * 0.3, lambda z, i: box(s * 0.56, s * 0.4, 0.7, 0, 0, z, K.l))]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, -d * 0.3), (-w * 0.3, -d * 0.5), (w * 0.4, -d * 0.44), (w * 0.5, d * 0.1), (w * 0.2, d * 0.5), (-w * 0.4, d * 0.4)], 0.9, c=K.a, s="plain"), box(w * 0.8, 0.9, 0.9, y=0.5, c=K.b), box(0.9, 0.9, d * 0.8, y=0.5, c=K.b)]

    def lamp(K, h):
        return [sph(3, c=K.l, seg=8), beam(0, 0, 0, 1, h * 0.7, 0, 1.1, K.b), beam(1, h * 0.7, 0, -1.6, h, 0, 1, K.b), sph(1.9, -1.6, h + 1, 0, K.g, 1, seg=8)]

    def wall(K, l):
        return [row(5, l * 0.2, lambda x, i: sph(0, x, 0, i % 2 - 0.5, K.b if i % 2 else K.l, rx=l * 0.12, ry=4, rz=2.6, seg=8)), row(4, l * 0.24, lambda x, i: beam(x, 3, 0, x + 1, 8, 0, 0.7, K.g, 0.6))]


def hp_greatharp(K, R):
    return [K.base(20), beam(-20, 2, 14, -14, 36, 6, 3, K.b), beam(-14, 36, 6, 22, 16, 6, 3, K.b), row(9, 3.6, lambda x, i: beam(x + 1, 28 - i * 1.6, 6, x + 1, 3, -16 + i, 0.8, K.g, 0.7)), beam(-16, 3, -15, 18, 3, -8, 2.4, K.b), sph(3, -14, 38, 6, K.a)]


def hp_sledgesail(K, R):
    return [both(box(1.8, 2, 48, 11, 0, 0, K.b)), row(4, 12, lambda z, i: box(24, 1.4, 5, 0, 2, z, K.l if i % 2 else K.b)), beam(0, 3, 4, 0, 30, 6, 1.8, K.b), plt([(-19, 2), (0, -11), (19, 2), (0, 8)], 0.9, 0, 26, 2, K.a, s="plain", pitch=24), K.hide(14, 15, 7, 0, 14), at(K.cargo(9), 0, -16, 3), lit(1.4, 0, 5, -24, K.g)]


def hp_lightmoor(K, R):   # pools in which the light is kept
    return [around(5, 14, lambda x, z, a: [plt([(-6, -2), (0, -6), (6, -1), (3, 6), (-4, 5)], 1.4, x, 0.7, z, K.d, rot=a), plt([(-4, -1), (0, -4), (4, -1), (2, 4), (-3, 3)], 0.8, x, 1.6, z, "#3f9a78", 0.3, rot=a)]), K.hide(15, 15, 8), around(5, 22, lambda x, z, a: beam(x, 0, z, x * 0.94, 14, z * 0.94, 1, K.g if int(a) % 144 else K.b, 0.6 if int(a) % 144 else 0), 36)]


# ---------------------------------------------------------------------------------------------------- the night collectors
@world
class Cw(Kit):
    """The night side's collectors: long black fins that take the last warmth, warm pipes between them, small lit cabins below."""
    c, d, l, a, b, g, w = "#34486a", "#1a2233", "#6f86a8", "#c08038", "#544a5c", "#ffd070", "#60b0ff"

    def fins(K, w, d, h, n, x=0, z=0, rot=0, c=None):
        return at([row(n, d / n, lambda q, i: box(w * (1 - (i % 2) * 0.1), h, 1.6, 0, 0, q, c or (K.c if i % 2 else K.l)))], x, z, rot=rot)

    def house(K, w, d, h=14):
        return [K.fins(w * 0.62, d * 0.92, h, 7, -w * 0.18, 0), can(2, d * 0.96, -w * 0.18, h * 0.9, 0, K.a, seg=8), box(w * 0.26, h * 0.5, d * 0.3, w * 0.32, 0, d * 0.16, K.b), box(w * 0.26, h * 0.4, d * 0.26, w * 0.32, 0, -d * 0.24, K.b), row(2, d * 0.4, lambda z, i: box(w * 0.18, 0.8, 1.6, w * 0.32, h * (0.4 + i * 0.1), z - d * 0.04, K.g, 0.8)), can(1.4, w * 0.3, w * 0.14, h * 0.5, d * 0.16, K.a, rot=90, seg=8)]

    def hut(K, r, h=12):
        return [box(r * 1.5, h * 0.5, r * 1.5, c=K.b), K.fins(r * 1.3, r * 1.2, h, 4), box(r * 0.5, 1, 1.4, y=h * 0.4, z=-r * 0.8, c=K.g, e=0.9)]

    def base(K, r):
        return [cyl(r * 0.8, 2.6, c=K.d, seg=10), around(8, r * 0.82, lambda x, z, a: box(1.6, 3, r * 0.4, x, 0, z, K.c if int(a) % 90 else K.l, rot=a)), tor(r * 0.5, 0.9, y=2.6, c=K.a)]

    def mast(K, h):
        return [box(1.8, h, 1.8, c=K.b), row(5, h * 0.13, lambda y, i: box(h * (0.3 - abs(i - 2) * 0.05), 1, 3, 0, h * 0.6 + y, 0, K.c if i % 2 else K.l)), K.top(h + 1.4)]

    def tank(K, r):
        return [can(r * 0.5, r * 1.9, 0, r * 0.7, 0, K.a, seg=10), row(5, r * 0.36, lambda z, i: box(r * 1.7, r * 1.3, 1.4, 0, 0, z, K.c if i % 2 else K.d))]

    def dish(K, r):
        return [plt([(-r * 0.3, -r), (r * 0.3, -r), (r, r * 0.6), (-r, r * 0.6)], 1.2, c=K.d, pitch=22), around(5, 1, lambda x, z, a: beam(0, -2, r * 0.5, x * r * 0.9, 3, r * 0.5 + z * r * 1.3, 1, K.l), -36, 72), lit(1.6, 0, 1, r * 0.4, K.g)]

    def arm(K, l):
        return [can(1.4, l, c=K.a, rot=90, seg=8), row(7, l * 0.13, lambda x, i: box(1.2, 4, 5, x, -2, 0, K.c if i % 2 else K.l))]

    def rim(K, r):
        return [tor(r, 1.3, y=2.4, c=K.a), around(14, r, lambda x, z, a: box(1.4, 5, 5.4, x, 0, z, K.c if int(a / 25.7) % 2 else K.l, rot=a))]

    def gun(K):
        return [box(8, 5, 10, z=2, c=K.b), K.fins(13, 8, 6, 3, 0, 4), can(2, 17, 0, 4, -8, K.a, seg=8), row(3, 3, lambda z, i: can(3.4 - i * 0.4, 0.9, 0, 4, z - 10, K.l, seg=9)), lit(1.2, 0, 4, -17, K.g)]

    def cargo(K, s):
        return [box(s * 0.5, s * 0.36, s * 0.8, c=K.b), row(3, s * 0.24, lambda z, i: box(s * 0.7, s * 0.5, 0.9, 0, 0, z, K.c if i % 2 else K.l))]

    def sheet(K, w, d):
        return [box(w, 0.8, d, c=K.d), row(5, d * 0.2, lambda z, i: box(w, 1, 1, 0, 0.6, z, K.c if i % 2 else K.a))]

    def lamp(K, h):
        return [box(3.6, 1.6, 3.6, c=K.d), box(1, h, 1, c=K.b), row(3, 1.8, lambda y, i: box(6 - i, 0.8, 6 - i, 0, h + y, 0, K.c)), lit(1.8, 0, h + 3.4, 0, K.g)]

    def wall(K, l):
        return [row(8, l * 0.125, lambda x, i: box(1.4, 6, 4.4, x, 0, 0, K.c if i % 2 else K.l)), can(1, l, 0, 3, -2.4, K.a, rot=90, seg=6)]


def cw_finhall(K, R):   # a crown of fins round one warm drum
    return [cyl(12, 13, c=K.b, seg=10), cyl(9, 1, y=13, c="#c8742c", e=0.4, seg=10), around(18, 21, lambda x, z, a: box(1.6, 17 - int(a / 20) % 2 * 4, 15, x, 0, z, K.c if int(a / 20) % 2 else K.l, rot=a)), tor(16, 1.4, y=8, c=K.a)]


def cw_heatline(K, R):
    return [row(3, 14, lambda x, i: [can(2.4, 50, x, 6, 0, K.a, seg=8), row(6, 8, lambda z, j: box(10, 10 - (i + j) % 2 * 3, 1.4, x, 0, z, K.c if j % 2 else K.d))]), row(2, 48, lambda z, i: can(2.4, 30, 0, 6, z, K.a, rot=90, seg=8)), box(9, 5, 7, 0, 8, 6, K.b), box(5, 0.8, 1.4, 0, 13, 3.6, K.g, 0.9)]


def cw_parklamp(K, R):   # Selene's park: a tree of lamps, benches round it
    return [cyl(19, 1.6, c=K.d, seg=10), cyl(2, 24, c=K.b, seg=8), around(6, 1, lambda x, z, a: [beam(0, 14 + int(a) // 60 % 2 * 6, 0, x * 13, 20 + int(a) // 60 % 2 * 6, z * 13, 1, K.b), sph(2.8, x * 14, 21 + int(a) // 60 % 2 * 6, z * 14, K.g, 0.8, seg=8)]), around(3, 16, lambda x, z, a: box(12, 2.4, 3, x, 1, z, K.c, rot=a), 60)]
