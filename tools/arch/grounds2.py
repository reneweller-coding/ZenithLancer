"""The peoples of part two's own grounds (see grounds1.py)."""
from kit import *
from schemes import missile, spinning, legs


# ---------------------------------------------------------------------------------------------------- the relay
@world
class Re(Kit):
    """The relay: nothing but struts, hoops and wire; cabins are drums hung in the middle of a triangle of trusses."""
    c, d, l, a, b, g, w = "#5a7088", "#263442", "#a0b4c4", "#c8783c", "#46566a", "#80ffe8", "#ff6040"

    def truss(K, l, x=0, z=0, y=0, rot=0, w=5):
        n = max(3, int(l / 7))
        return at([both(box(1.1, 1.1, l, w / 2, 0, 0, K.l)), row(n, l / n, lambda q, i: box(w * 1.3, 0.8, 0.8, 0, 0.2, q, K.c, rot=34 if i % 2 else -34))], x, z, y, rot=rot)

    def house(K, w, d, h=15):
        r = min(w, d) * 0.5
        return [around(3, r * 0.72, lambda x, z, a: K.truss(r * 1.5, x, z, h * 0.5, a + 90)), around(3, r * 0.95, lambda x, z, a: [cyl(3, h * 0.8, x, 0, z, K.d, seg=8), lit(1.3, x, h * 0.9, z, K.g)], 60), cyl(r * 0.42, h * 0.8, y=h * 0.2, c=K.b, seg=10), cyl(r * 0.3, 1.4, y=h, c=K.a, seg=10), tor(r * 0.46, 1, y=h * 0.7, c=K.l), around(3, r * 0.5, lambda x, z, a: beam(x * 0.7, h * 0.6, z * 0.7, x * 1.4, h * 0.6, z * 1.4, 1.4, K.d))]

    def hut(K, r, h=12):
        return [cyl(r * 0.66, h * 0.7, y=h * 0.2, c=K.b, seg=10), tor(r * 0.9, 1, y=h * 0.5, c=K.l), around(3, 1, lambda x, z, a: beam(x * r, 0, z * r, x * r * 0.6, h * 0.6, z * r * 0.6, 1.2, K.d)), lit(1.2, 0, h * 0.94 + 1, 0, K.g)]

    def base(K, r):
        return [around(3, r * 0.56, lambda x, z, a: K.truss(r * 1.5, x, z, 2, a + 90, 3)), cyl(r * 0.5, 1.6, y=1.4, c=K.d, seg=10), around(3, r, lambda x, z, a: cyl(r * 0.16, 3, x, 0, z, K.a, seg=8), 60)]

    def mast(K, h):
        return [around(3, 1, lambda x, z, a: beam(x * h * 0.16, 0, z * h * 0.16, x * 0.8, h, z * 0.8, 1, K.l)), row(3, h * 0.2, lambda y, i: tor(h * (0.12 + i * 0.03), 0.7, 0, h * 0.54 + y, 0, K.a if i == 1 else K.c, seg=9)), K.top(h + 1)]

    def tank(K, r):
        return [around(3, r * 0.5, lambda x, z, a: cyl(r * 0.42, r * 1.5, x, 0, z, K.c if a else K.b, seg=10)), tor(r * 0.92, 1, y=r * 0.5, c=K.l), tor(r * 0.92, 1, y=r * 1.2, c=K.l), cyl(r * 0.2, r * 1.7, c=K.a, seg=8)]

    def dish(K, r):
        return [tor(r, 0.9, c=K.l, pitch=26), tor(r * 0.56, 0.7, y=-0.6, c=K.c, pitch=26, seg=9), box(r * 1.9, 0.6, 0.6, c=K.c), around(3, 1, lambda x, z, a: beam(x * r * 0.9, -z * r * 0.4, z * r * 0.85, 0, r * 0.7, -r * 0.3, 0.6, K.d)), lit(1.4, 0, r * 0.74, -r * 0.3, K.g)]

    def arm(K, l):
        return [K.truss(l, rot=90, w=3.4)]

    def rim(K, r):
        return [tor(r, 0.8, y=5, c=K.l), around(6, r, lambda x, z, a: [beam(x * 1.08, 0, z * 1.08, x * 0.96, 6, z * 0.96, 1.2, K.c), lit(0.9, x * 0.96, 7, z * 0.96, K.g if int(a) % 120 else K.w)])]

    def gun(K):
        return [cyl(5, 5, c=K.b, seg=10), K.truss(19, 0, -9, 4.6, 0, 4), tube(1.1, 20, 0, 4.6, -10, K.d), tor(3.6, 0.8, 0, 4.6, -13, K.a, pitch=90, seg=8), lit(1.1, 0, 6.4, 0, K.w)]

    def cargo(K, s):
        return [cyl(s * 0.3, s * 0.36, c=K.b, seg=10), tor(s * 0.32, 0.7, y=s * 0.18, c=K.l, seg=9), tor(s * 0.44, 0.7, y=0.6, c=K.a, seg=9)]

    def sheet(K, w, d):
        return [box(w, 0.6, d, c="#30506a", e=0.06), both(box(0.8, 1, d, w * 0.5, 0, 0, K.l)), row(3, d * 0.44, lambda z, i: box(w, 1, 0.8, 0, 0, z, K.l))]

    def lamp(K, h):
        return [around(3, 1, lambda x, z, a: beam(x * 3.4, 0, z * 3.4, 0, h, 0, 0.8, K.l)), tor(2.8, 0.7, y=h, c=K.a, seg=8), lit(1.8, y=h, c=K.g)]

    def wall(K, l):
        return [K.truss(l, 0, 0, 5, 90, 3), row(3, l * 0.44, lambda x, i: box(1.4, 5, 1.4, x, 0, 0, K.d))]


def re_hoopstack(K, R):   # five hoops, the signal climbs from one to the next
    return [K.base(15), row(5, 6, lambda y, i: tor(21 - i * 3.4, 1.2, 0, 17 + y, 0, [K.l, K.c][i % 2], pitch=i * 5)), cyl(2.4, 34, c=K.d, seg=8), around(3, 1, lambda x, z, a: beam(x * 21, 5, z * 21, x * 7, 29, z * 7, 0.8, K.a)), sph(3, y=34, c=K.g, e=0.9)]


def re_crosscable(K, R):
    return [around(4, 23, lambda x, z, a: [cyl(4, 15, x, 0, z, K.d, seg=8), tor(4.4, 1, x, 14, z, K.a, seg=8)], 45), at([K.truss(44, 0, 0, 13), K.truss(44, 0, 0, 15, 90)], rot=45), cyl(9, 7, y=12, c=K.b, seg=10), tor(10, 1, y=16, c=K.l), lit(1.8, y=20, c=K.g)]


def re_wireharp(K, R):
    return [both(K.truss(46, 17, 0, 12)), both(row(2, 40, lambda z, i: box(2, 12, 2, 17, 0, z, K.d))), row(11, 4, lambda z, i: beam(-16, 13, z, 16, 13, z * 0.5, 0.5, K.g if i % 3 == 0 else K.l, 0.5 if i % 3 == 0 else 0)), cyl(6, 9, c=K.b, seg=10)]


# ---------------------------------------------------------------------------------------------------- the glass nests
@world
class Ns(Kit):
    """The nest builders: glass thread wound to bowls and bottles, propped on needles; never a flat wall."""
    c, d, l, a, b, g, w = "#6f9ab0", "#2a4252", "#b4d4dc", "#a86a9a", "#4f7a8a", "#d0ffff", "#ffb0e0"
    skin = "crystal"

    def bowl(K, r, h, x=0, z=0, y=0, c=None, n=3):
        """A nest: coils one on the other, open above."""
        return [tor(r * (0.76 + 0.24 * i / max(1, n - 1)), h / n * 0.62, x, y + h * (i + 0.5) / n, z, [c or K.c, K.l, K.b][i % 3], seg=9) for i in range(n)] + [cyl(r * 0.7, 0.8, x, y + 0.6, z, K.d, seg=9)]

    def needles(K, n, r, h, start=0, lean=62):
        return around(n, r, lambda x, z, a: cry(1.5, h, x, h * 0.36, z, K.l if int(a) % 120 else K.a, 0.06, seg=5, pitch=lean, rot=a), start)

    def house(K, w, d, h=14):
        r = min(w, d)
        return [K.bowl(r * 0.3, h * 0.8, -w * 0.18, d * 0.14, 3), K.bowl(r * 0.22, h * 0.6, w * 0.24, -d * 0.02, 1, K.b), K.bowl(r * 0.16, h * 0.5, -w * 0.12, -d * 0.32, 0, K.a, 2), at(K.needles(7, r * 0.42, h * 1.3, 10), 0, 0), sph(r * 0.09, -w * 0.18, h * 0.4, d * 0.14, K.g, 0.6), sph(r * 0.07, w * 0.24, h * 0.3, -d * 0.02, K.g, 0.6, seg=8)]

    def hut(K, r, h=12):
        return [K.bowl(r * 0.94, h * 0.7), dom(r * 0.6, y=h * 0.3, c=K.b, ry=h * 0.4), sph(1.8, y=h * 0.74, c=K.g, e=0.7, seg=8)]

    def base(K, r):
        return [cyl(r * 0.8, 2.4, c=K.d, seg=9), tor(r * 0.86, 1.8, y=1.8, c=K.c, seg=9), K.needles(5, r * 0.9, r * 0.6, 20, 40)]

    def mast(K, h):
        return [cry(2, h * 1.2, y=h * 0.5, c=K.l, seg=5, pitch=88), K.bowl(h * 0.16, h * 0.14, 0, 0, h * 0.5, K.a, 2), K.needles(3, 4, h * 0.6, 0, 66), sph(1.8, y=h * 1.06, c=K.g, e=0.9, seg=8)]

    def tank(K, r):   # a bottle
        return [sph(0, y=r * 0.5, c=K.b, rx=r * 0.94, ry=r * 0.7, rz=r * 0.94), cyl(r * 0.4, r * 0.7, y=r * 0.9, c=K.c, r2=r * 0.26, seg=9), tor(r * 0.3, 1, y=r * 1.6, c=K.l, seg=9), tor(r * 0.94, 1, y=r * 0.5, c=K.l)]

    def dish(K, r):
        return [tor(r * 0.9, 1.4, c=K.l, pitch=24, seg=9), tor(r * 0.6, 1.2, y=-1, c=K.c, pitch=24, seg=9), cyl(r * 0.44, 1, y=-1.4, c=K.d, pitch=24, seg=9), sph(1.7, 0, 1, 0, K.g, 0.8, seg=8)]

    def arm(K, l):
        return [cry(1.4, l * 0.6, l * 0.24, 0, 0, K.l, seg=5, rot=90), cry(1.4, l * 0.6, -l * 0.24, 0, 0, K.l, seg=5, rot=-90), tor(3, 1, c=K.a, seg=8)]

    def rim(K, r):
        return [tor(r, 1.4, y=1.4, c=K.c, seg=12), tor(r * 1.04, 1.2, y=3.4, c=K.l, seg=12), K.needles(8, r, r * 0.5, 0, 50)]

    def gun(K):
        return [K.bowl(6, 5, 0, 2), sph(0, y=4, z=2, c=K.b, rx=4, ry=4, rz=5), both(cry(1.3, 20, 1.8, 5, -8, K.l, 0.06, seg=5)), sph(1.8, 0, 5, -9, K.g, 0.9, seg=8)]

    def cargo(K, s):
        return [sph(0, y=s * 0.24, c=K.b, rx=s * 0.26, ry=s * 0.3, rz=s * 0.26), tor(s * 0.36, 1, y=s * 0.12, c=K.l, seg=9), sph(s * 0.11, 0, s * 0.54, 0, K.g, 0.5, seg=8)]

    def sheet(K, w, d):
        return [row(5, d * 0.22, lambda z, i: box(w * (1 - abs(i - 2) * 0.12), 0.8, 1, 0, 0, z, K.l if i % 2 else K.c)), beam(-w * 0.4, 0, -d * 0.4, w * 0.4, 0, d * 0.4, 0.8, K.b), beam(w * 0.4, 0, -d * 0.4, -w * 0.4, 0, d * 0.4, 0.8, K.b)]

    def lamp(K, h):
        return [cry(1, h * 1.1, y=h * 0.5, c=K.l, seg=5, pitch=86), tor(2.8, 0.9, y=h, c=K.c, seg=8), sph(1.9, y=h + 0.6, c=K.g, e=0.9, seg=8)]

    def wall(K, l):
        return [row(5, l / 5, lambda x, i: cry(1.6, 11, x, 3, 0, K.l if i % 2 else K.c, 0.05, seg=5, pitch=58, rot=40 if i % 2 else -40)), box(l, 1.4, 1.4, y=2, c=K.b)]


def ns_brood(K, R):
    return [K.bowl(21, 12, n=4), around(5, 10, lambda x, z, a: sph(0, x, 4, z, K.a if int(a) % 144 else K.g, 0.1 if int(a) % 144 else 0.35, rx=4, ry=3.4, rz=5.4, rot=a)), sph(4.6, y=5, c=K.l), K.needles(7, 22, 16, 0, 54)]


def ns_hangnests(K, R):   # bottles hung from three needles leaned together
    return [around(3, 1, lambda x, z, a: beam(x * 24, 0, z * 24, x * 2, 34, z * 2, 1.8, K.l)), around(3, 13, lambda x, z, a: at(K.tank(6.4), x, z, 6), 60), at(K.bowl(7, 5, 0, 0, 26, K.a, 2)), sph(2.4, y=36, c=K.g, e=0.8, seg=8)]


def ns_threadwheel(K, R):
    return [K.bowl(8, 8), spinning([around(9, 1, lambda x, z, a: beam(x * 7, 10, z * 7, x * 22, 13, z * 22, 1, K.l if int(a) % 120 else K.a)), tor(15, 0.7, y=11.6, c=K.c, seg=9), tor(21, 0.7, y=13, c=K.c, seg=9)], 14), sph(3, y=11, c=K.g, e=0.8)]


# ---------------------------------------------------------------------------------------------------- the engine city's tracks
@world
class Tk(Kit):
    """The walking city: every house is a wagon with caterpillar tracks to both sides, plates bolted over plates, a chimney aft."""
    c, d, l, a, b, g, w = "#7c5a44", "#2e2826", "#a08a70", "#3f7f80", "#5e4a40", "#ffc070", "#ff5030"

    def track(K, l, x=0, z=0, w=6, h=6):
        return both([hul(l, w, h, x, h * 0.5, z, K.d, shape="blob", round=3), row(int(l / 5), 5, lambda q, i: box(w + 0.8, 0.7, 1.6, x, h, q + z, K.l))])

    def house(K, w, d, h=15):
        return [K.track(d * 0.96, w * 0.38, 0, w * 0.17, h * 0.4), box(w * 0.62, h * 0.7, d * 0.84, y=2, c=K.c, t=0.08), box(w * 0.5, h * 0.24, d * 0.4, y=h * 0.7 + 2, z=d * 0.12, c=K.a, t=0.1), plt([(-w * 0.2, -d * 0.1), (w * 0.24, -d * 0.12), (w * 0.2, d * 0.1), (-w * 0.24, d * 0.08)], 1, w * 0.02, h * 0.7 + 2.6, -d * 0.22, K.b), both(cyl(w * 0.05, h * 0.8, w * 0.16, h * 0.7, d * 0.34, K.d, seg=8)), row(3, w * 0.14, lambda x, i: lit(1.1, x, h * 0.5, -d * 0.43, K.g))]

    def hut(K, r, h=12):
        return [K.track(r * 2, r * 0.7, 0, r * 0.4, h * 0.4), box(r * 1.1, h * 0.7, r * 1.6, y=1, c=K.c, t=0.1), box(r * 0.8, 1.4, r * 0.7, y=h * 0.7 + 1, z=r * 0.2, c=K.a), lit(1.1, 0, h * 0.5, -r * 0.84, K.g)]

    def base(K, r):
        return [K.track(r * 2, r * 0.7, 0, r * 0.44, 4), box(r * 1.3, 2.4, r * 1.7, y=0.6, c=K.b)]

    def mast(K, h):
        return [box(8, 3, 12, c=K.d), box(3, h, 3, c=K.c, t=0.5), row(3, h * 0.2, lambda y, i: box(h * (0.32 - i * 0.07), 1.4, 2.4, 0, h * 0.6 + y, 0, K.a if i == 1 else K.l)), K.top(h + 1)]

    def tank(K, r):
        return [K.track(r * 2, r * 0.7, 0, r * 0.36, 4), can(r * 0.6, r * 1.7, 0, r * 0.7, 0, K.a, seg=12), row(3, r * 0.56, lambda z, i: can(r * 0.64, 1.2, 0, r * 0.7, z, K.l, seg=12))]

    def dish(K, r):
        return [box(r * 1.7, 1.6, r * 1.3, c=K.c, pitch=26, t=0.3), box(r * 1.1, 1, r * 0.8, y=1, c=K.d, pitch=26), box(1.4, 1.4, r * 1.6, y=1, c=K.l, pitch=26), lit(1.2, 0, 4, 0, K.w)]

    def arm(K, l):
        return [box(l, 2.4, 2.4, y=-1, c=K.b), row(6, l / 6, lambda x, i: box(l * 0.07, 1, 3.6, x, 1.4, 0, K.l)), box(l * 0.2, 4, 5, -l * 0.3, -2, 0, K.a)]

    def rim(K, r):
        return around(14, r, lambda x, z, a: box(r * 0.36, 2.4, 3.4, x, 0, z, K.d if int(a / 25.7) % 2 else K.l, rot=a))

    def gun(K):
        return [box(11, 5, 12, z=1, c=K.c, t=0.2), box(6, 2, 6, y=5, z=2, c=K.a), tube(2.4, 17, 0, 3.4, -11, K.d), both(box(2, 3, 9, 6.4, 1, 0, K.b)), lit(1, 2, 7.6, 2, K.w)]

    def cargo(K, s):
        return [both(can(s * 0.16, s * 0.2, s * 0.32, s * 0.16, -s * 0.2, K.d, rot=90, seg=8)), both(can(s * 0.16, s * 0.2, s * 0.32, s * 0.16, s * 0.2, K.d, rot=90, seg=8)), box(s * 0.56, s * 0.36, s * 0.9, y=s * 0.12, c=K.b), box(s * 0.3, 0.8, s * 0.4, y=s * 0.48, c=K.a)]

    def sheet(K, w, d):
        return [box(w * 0.6, 1, d, -w * 0.2, 0, 0, K.c), box(w * 0.5, 1.4, d * 0.8, w * 0.22, 0, d * 0.06, K.b, rot=4), box(w * 0.3, 1.8, d * 0.3, 0, 0, -d * 0.2, K.a)]

    def lamp(K, h):
        return [box(4, 2.4, 6, c=K.d), box(1.6, h, 1.6, z=1, c=K.b), box(3, 3, 4, y=h, z=-1, c=K.l), lit(1.7, 0, h + 1.6, -3.4, K.g)]

    def wall(K, l):
        return [hul(l, 4, 6, 0, 3, 0, K.d, shape="blob", round=3, rot=90), row(int(l / 4), 4, lambda x, i: box(1.6, 0.8, 5, x, 5.6, 0, K.l))]


def tk_landship(K, R):   # a house as a ship on four tracks
    return [row(2, 27, lambda z, i: K.track(25, 20, z, 9, 7)), box(26, 11, 50, y=4, c=K.c, t=0.12), box(18, 7, 20, y=15, z=8, c=K.b, t=0.1), box(12, 6, 9, y=22, z=6, c=K.a), both(cyl(2.4, 18, 6, 15, 21, K.d, seg=8)), row(3, 9, lambda z, i: both(lit(1.1, 11.6, 13, z - 4, K.g))), box(20, 2, 7, y=9, z=-25, c=K.l, pitch=-24)]


def tk_engineblock(K, R):
    return [box(44, 6, 50, c=K.d), both(row(4, 11, lambda z, i: [cyl(4.6, 13, 12, 5, z, K.c if i % 2 else K.b, seg=9), cyl(3, 1.4, 12, 18, z, K.l, seg=8)])), can(4, 52, 0, 12, 0, K.a, seg=10), row(4, 11, lambda z, i: both(beam(1, 13, z, 11, 17, z, 1.4, K.l))), both(cyl(3, 24, 20, 0, 22, K.d, seg=8)), row(2, 40, lambda z, i: lit(1.4, 0, 17, z, K.g))]


def tk_wheelstack(K, R):
    return [row(3, 6, lambda y, i: [cyl(15 - i * 3, 5, i * 2 - 2, y, i - 1, K.d if i % 2 else K.b, seg=14), cyl(6 - i, 0.8, i * 2 - 2, y + 5, i - 1, K.l, seg=8)]), can(10, 5, 15, 9, -9, K.d, rot=40, seg=12), can(5, 5.6, 15, 9, -9, K.l, rot=40, seg=8), box(9, 6, 9, -16, 0, 14, K.a, rot=20)]


def tk_rampcrew(K, R):
    return [box(20, 3, 30, 0, 8, -6, K.c, pitch=22), both(box(2, 3, 30, 10, 10, -6, K.l, pitch=22)), K.track(26, 14, 14, 7, 6), box(22, 13, 17, y=2, z=16, c=K.b, t=0.1), box(14, 2, 9, y=15, z=16, c=K.a), both(lit(1.3, 9, 16, 9, K.g))]


# ---------------------------------------------------------------------------------------------------- the heath villages
@world
class Vi(Kit):
    """Heath villages: long mounds with grass on their backs, only the fronts are timber, ring walls of field stone."""
    c, d, l, a, b, g, w = "#7a7040", "#43382c", "#a08c6c", "#b05a3a", "#6c6458", "#ffd880", "#ff6040"

    def mound(K, w, l, h, x=0, z=0, rot=0, c=None):
        """A turf house, its timber gable towards -z."""
        return at([sph(0, 0, 0, l * 0.06, c or K.c, rx=w / 2, ry=h, rz=l / 2, noise=0.06), box(w * 0.66, h * 0.7, 2, 0, 0, -l * 0.42, K.l), box(w * 0.84, 1.4, 2.6, 0, h * 0.68, -l * 0.42, K.a), box(w * 0.18, h * 0.5, 0.8, 0, 0, -l * 0.42 - 1.2, K.d), box(1.6, 1, l * 0.6, 0, h * 0.94, l * 0.08, K.b)], x, z, rot=rot)

    def stones(K, n, r, start=0, arc=360.0, s=3.4):
        return around(n, r, lambda x, z, a: sph(0, x, 0, z, K.b if int(a) % 80 > 20 else K.l, rx=s, ry=s, rz=s * 0.8, rot=a, noise=0.2, s="rock", seg=8), start, arc)

    def house(K, w, d, h=12):
        return [K.mound(w * 0.44, d * 0.94, h, -w * 0.24, 0), K.mound(w * 0.38, d * 0.62, h * 0.8, w * 0.27, d * 0.14, -8, "#6a7440"), sph(3.4, w * 0.24, 1, -d * 0.34, K.b, seg=8, noise=0.2, s="rock"), sph(2.6, w * 0.36, 1, -d * 0.28, K.l, seg=8, noise=0.2, s="rock"), beam(w * 0.06, 0, -d * 0.4, w * 0.06, h, -d * 0.4, 1.2, K.d), lit(1.5, w * 0.06, h, -d * 0.4, K.g)]

    def hut(K, r, h=10):
        return [K.mound(r * 1.6, r * 2, h), lit(1.2, r * 0.5, h * 0.5, -r, K.g)]

    def base(K, r):
        return [cyl(r * 0.9, 1.6, c=K.d, seg=9), K.stones(9, r * 0.9, 0, 360, r * 0.2)]

    def mast(K, h):
        return [box(2.4, h, 2.4, c=K.l, t=0.4), plt([(0, -h * 0.02), (h * 0.3, 0), (h * 0.26, h * 0.12), (0, h * 0.1)], 0.8, y=h * 0.84, c=K.a, s="plain"), K.stones(4, 4, 0, 360, 2.4), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 0.9, r * 1.1, c=K.b, seg=9), cyl(r, r * 0.7, y=r, c=K.c, r2=r * 0.2, seg=9), box(r * 0.5, 1, r * 1.1, y=r * 1.2, c=K.a, rot=30)]

    def dish(K, r):
        return [tor(r * 0.9, 1.4, c=K.l, pitch=24), plt([(0, -r * 0.8), (r * 0.7, r * 0.5), (-r * 0.7, r * 0.5)], 1, c=K.a, pitch=24, s="plain"), sph(1.6, 0, 3, 0, K.g, 0.7, seg=8)]

    def arm(K, l):
        return [can(1.3, l, c=K.l, rot=90, seg=6), row(5, l * 0.18, lambda x, i: plt([(-1.6, 0), (1.6, 0), (0, 6)], 0.7, x, -1, 0, K.a if i % 2 else K.c, s="plain"))]

    def rim(K, r):
        return K.stones(13, r, 0, 360, r * 0.18)

    def gun(K):
        return [sph(0, y=2, z=3, c=K.c, rx=7, ry=5, rz=7), box(9, 5, 2, z=-3, c=K.l), tube(1.9, 14, 0, 4, -9, K.d), tor(2.4, 0.8, 0, 4, -13, K.a, pitch=90, seg=8), lit(1.1, 3, 6, -3, K.g)]

    def cargo(K, s):   # peat, stacked
        return [row(3, s * 0.24, lambda z, i: box(s * 0.7, s * 0.3, s * 0.2, 0, 0, z, K.d)), row(2, s * 0.24, lambda z, i: box(s * 0.6, s * 0.24, s * 0.2, 0, s * 0.3, z, "#5a4630"))]

    def sheet(K, w, d):
        return [row(4, w * 0.26, lambda x, i: box(w * 0.22, 0.9, d * (1 - i % 2 * 0.1), x, 0, 0, "#6a7440" if i % 2 else K.c))]

    def lamp(K, h):
        return [sph(2.6, 0, 0.6, 0, K.b, seg=8), beam(0, 0, 0, 0.6, h, 0, 1.2, K.l), box(6, 1, 1, y=h - 0.4, c=K.l), both(sph(1.7, 2.8, h - 2.6, 0, K.g, 0.9, seg=8))]

    def wall(K, l):
        return [row(5, l / 5, lambda x, i: sph(0, x, 0, i % 2 - 0.5, K.b if i % 2 else K.l, rx=l * 0.12, ry=5 - i % 2, rz=2.6, noise=0.2, s="rock", seg=8))]


def vi_ringfort(K, R):
    return [K.stones(15, 25, 14, 332, 4), around(4, 14, lambda x, z, a: K.mound(12, 17, 8, x, z, a + 180, K.c if int(a) % 90 == 0 else "#6a7440"), 0), cyl(4, 1.4, c=K.d, seg=8), sph(2.6, y=2, c=K.g, e=0.8, seg=8)]


def vi_sheepfold(K, R):
    return [K.stones(12, 20, 20, 320, 3.6), K.mound(15, 20, 8, 0, 10), row(5, 5, lambda x, i: [sph(0, x * 1.1, 1.8, -8 + i % 2 * 5 - i, "#b0a890", rx=1.8, ry=1.6, rz=2.8, rot=i * 50, seg=8)]), lit(1.4, 6, 8, -3, K.g)]


def vi_barrow(K, R):   # a burial mound with its ring of stones
    return [sph(0, c=K.c, rx=17, ry=11, rz=19, noise=0.08), around(9, 21, lambda x, z, a: box(4, 9 + int(a) % 3 * 2, 2.6, x, 0, z, K.b if int(a) % 80 else K.l, rot=a, t=0.3)), box(9, 8, 5, z=-17, c=K.b), box(12, 2, 6, y=8, z=-17, c=K.l), box(4, 5, 1, z=-19.8, c=K.d), lit(1.4, 0, 4, -20.6, K.g)]


def vi_windrow(K, R):   # beds of turf with hedges against the wind
    return [row(4, 11, lambda x, i: [box(7, 1.6, 40, x, 0, 0, K.d), row(4, 9, lambda z, j: sph(0, x, 2, z + i % 2 * 3, "#6a7440" if (i + j) % 2 else "#8a7a40", rx=3, ry=2, rz=4, seg=8))]), row(2, 46, lambda z, i: [row(6, 8, lambda x, j: sph(0, x, 1, z, K.c, rx=5, ry=5, rz=2.4, seg=8))])]


# ---------------------------------------------------------------------------------------------------- the slag floes
@world
class Sl(Kit):
    """Slag floes: buckled plates of cooled slag as rafts, blocks cut from it, chutes of pale firebrick, cables to hold on."""
    c, d, l, a, b, g, w = "#6e5a52", "#362c2c", "#a8927e", "#c05a30", "#544a50", "#ffb060", "#ff5030"

    def floe(K, r, x=0, z=0, y=0, rot=0, c=None, lean=0):
        pts = [(r * k * math.cos(math.radians(q)), r * k * math.sin(math.radians(q))) for q, k in ((0, 1), (55, 0.86), (100, 1.0), (160, 0.9), (215, 1.0), (265, 0.84), (310, 0.96))]
        return at(plt(pts, 3, y=1.5, c=c or K.d, pitch=lean), x, z, y, rot=rot)

    def block(K, w, h, d, x=0, z=0, rot=0, c=None, y=2.6):
        return at([box(w, h, d, c=c or K.c, t=0.1), box(w * 0.76, 0.8, d * 0.76, y=h, c=K.b), box(w * 0.2, 1, d * 0.86, w * 0.1, h + 0.4, 0, K.l)], x, z, y, rot=rot)

    def house(K, w, d, h=14):
        r = min(w, d) * 0.5
        return [K.floe(r * 1.06, 0, 0, 0, 10), K.block(w * 0.4, h * 0.8, d * 0.46, -w * 0.18, d * 0.1, 8), K.block(w * 0.3, h * 0.6, d * 0.36, w * 0.2, d * 0.06, -12, K.b), K.block(w * 0.34, h * 0.4, d * 0.2, 0, -d * 0.28, 4, K.a), beam(-w * 0.18, h, d * 0.1, w * 0.24, h * 0.7, d * 0.06, 2.4, K.l), lit(1.4, -w * 0.1, h * 0.5, -d * 0.15, K.g), lit(1.4, w * 0.14, h * 0.5, -d * 0.4, K.g)]

    def hut(K, r, h=11):
        return [K.floe(r * 1.1), K.block(r * 1.1, h * 0.7, r * 1.2, 0, 0, 10), lit(1.1, 0, h * 0.4, -r * 0.8, K.g)]

    def base(K, r):
        return [K.floe(r * 1.05, 0, 0, 0, 20), K.floe(r * 0.7, 0, 0, 1.4, 60, K.b)]

    def mast(K, h):
        return [K.floe(h * 0.16), box(3, h * 0.5, 3, y=2, c=K.l, t=0.2), box(1.6, h * 0.5, 1.6, y=h * 0.5, c=K.b), both(beam(h * 0.2, 1, 3, 0, h * 0.9, 0, 0.6, K.d)), box(h * 0.24, 1.4, 1.4, y=h * 0.8, c=K.a), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 0.94, r * 0.8, c=K.l, seg=8, r2=r), cyl(r * 0.8, 0.8, y=r * 0.8, c="#a8401c", e=0.35, seg=8), row(3, r * 0.5, lambda x, i: plt([(-r * 0.2, -r * 0.2), (r * 0.24, -r * 0.1), (0, r * 0.26)], 0.8, x, r * 0.9, (i % 2) * r * 0.5 - r * 0.3, K.d, rot=i * 60)), both(box(2, r, 4, r, 0, 0, K.b))]

    def dish(K, r):
        return [plt([(-r, -r * 0.6), (r * 0.5, -r * 0.8), (r, r * 0.3), (0, r * 0.8), (-r * 0.8, r * 0.4)], 1.8, c=K.l, pitch=24), plt([(-r * 0.5, -r * 0.3), (r * 0.3, -r * 0.4), (r * 0.5, r * 0.2), (-r * 0.3, r * 0.4)], 1, y=1.4, c=K.d, pitch=24), lit(1.3, 0, 4, 0, K.g)]

    def arm(K, l):
        return [box(l, 3, 3.6, y=-1.6, c=K.l), box(l * 0.96, 0.9, 1.6, y=1.4, c="#a8401c", e=0.3), row(3, l * 0.34, lambda x, i: box(2, 4, 5, x, -2.4, 0, K.b))]

    def rim(K, r):
        return around(7, r, lambda x, z, a: K.floe(r * 0.36, x, z, 0, a, K.b if int(a / 51.4) % 2 else K.d, 12))

    def gun(K):
        return [K.block(11, 5, 10, 0, 2, 0, None, 0), tube(2.6, 15, 0, 3.6, -10, K.l), box(4, 1.4, 8, y=6.6, z=1, c=K.a), cyl(1.8, 0.8, 0, 6.8, -4, K.g, 0.8, seg=8)]

    def cargo(K, s):
        return [box(s * 0.7, s * 0.3, s * 0.5, c=K.b, rot=10), box(s * 0.5, s * 0.26, s * 0.5, 0, s * 0.3, 0, K.c, rot=-20), box(s * 0.3, 0.7, s * 0.14, 0, s * 0.56, 0, K.a, rot=-20)]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, -d * 0.36), (w * 0.2, -d * 0.5), (w * 0.5, -d * 0.1), (w * 0.4, d * 0.5), (-w * 0.44, d * 0.4)], 1.4, c=K.b), beam(-w * 0.3, 1, -d * 0.2, w * 0.2, 1, d * 0.3, 0.8, K.g, 0.4)]

    def lamp(K, h):
        return [K.block(5, 3, 5, 0, 0, 20, None, 0), box(1.4, h, 1.4, c=K.l), box(4.4, 1, 4.4, y=h, c=K.b), sph(1.9, y=h + 2.4, c=K.g, e=1, seg=8)]

    def wall(K, l):
        return [row(4, l / 4, lambda x, i: plt([(-l * 0.13, -2), (l * 0.1, -3), (l * 0.13, 2), (-l * 0.1, 3)], 2.4, x, 3, 0, K.b if i % 2 else K.c, pitch=50 if i % 2 else 36))]


def sl_chute(K, R):   # a stream of slag led over three steps
    return [K.floe(28, 0, 0, 0, 30), row(3, 17, lambda z, i: [box(20, 13 - i * 5, 15, 0, 1, 16 - i * 17 + 2, [K.c, K.b, K.l][i]), box(6, 0.9, 16, 0, 14.6 - i * 5, 16 - i * 17 + 2, "#e06a28", 0.55)]), both(K.block(9, 17, 13, 17, 15, 4)), both(lit(1.4, 13, 13, 4, K.g))]


def sl_cutters(K, R):
    return [K.floe(23, 0, 2, 0, 0), K.block(15, 8, 13, 5, 9, 10), K.block(13, 6, 11, -9, 4, -6, K.b), box(30, 1, 1.4, 0, 9, -9, "#ff9040", 0.8, rot=20), both(beam(17, 2, -13, 14, 14, -9, 2, K.l)), beam(-14, 14, -9, 14, 14, -9, 2, K.a), K.block(9, 4, 7, 10, -17, 30, K.a)]


def sl_plateramp(K, R):   # plates pushed up against each other
    return [row(5, 8, lambda z, i: at(K.floe(17 - i % 2 * 3, i % 2 * 5 - 2, 0, 5 + i, i * 50, [K.d, K.c, K.b][i % 3], -30), 0, z)), beam(-20, 1, 14, 13, 21, 6, 1.4, K.l), K.top(22, 1.6, x=13, z=6)]


# ---------------------------------------------------------------------------------------------------- the war fleet's hulks
@world
class Hk(Kit):
    """Hulks of the fleet in the dwarf's clouds: keels, gun decks and bridges cut out of battleships, hung on braces."""
    c, d, l, a, b, g, w = "#6a5a50", "#2e2a2c", "#978674", "#a83c34", "#4c5660", "#ffc870", "#ff4030"

    def keel(K, l, w, h, x=0, z=0, y=None, rot=0, c=None):
        """An armoured hull: prow, a red band, a row of ports."""
        return at([hul(l, w, h, 0, h * 0.5, 0, c or K.c, shape="wedge", belly=0.3), box(w * 0.2, 1.4, l * 0.6, y=h * 0.96, z=l * 0.08, c=K.l), box(w * 0.7, 1, l * 0.07, y=h * 0.9, z=l * 0.1, c=K.a)], x, z, y or 0, rot=rot)

    def turret(K, x=0, z=0, y=0, s=1.0, rot=0):
        return at([cyl(4, 2.6, c=K.b, seg=8), box(5.4, 2.4, 6, y=2.4, z=0.6, c=K.l, t=0.2), tube(0.9, 9, 1.4, 3.6, -5, K.d, m=1)], x, z, y, rot=rot, s=s)

    def house(K, w, d, h=15):
        return [K.keel(d * 0.98, w * 0.42, h * 0.7, -w * 0.2, 0), K.keel(d * 0.7, w * 0.34, h * 0.56, w * 0.26, d * 0.1, 0, 0, K.b), box(w * 0.24, h * 0.44, d * 0.26, -w * 0.2, h * 0.64, d * 0.16, K.l, t=0.24), K.turret(-w * 0.2, -d * 0.16, h * 0.66, 0.9), beam(-w * 0.1, h * 0.4, d * 0.2, w * 0.3, h * 0.3, d * 0.2, 2.4, K.d), row(3, d * 0.14, lambda z, i: lit(1.1, w * 0.26, h * 0.6, z, K.g))]

    def hut(K, r, h=12):
        return [K.keel(r * 2, r * 1.2, h * 0.7), box(r * 0.7, h * 0.4, r * 0.7, y=h * 0.6, z=r * 0.3, c=K.l, t=0.2), lit(1.1, 0, h * 0.8, -r * 0.2, K.g)]

    def base(K, r):
        return [around(4, 1, lambda x, z, a: beam(x * r, 0.8, z * r, x * r * 0.3, 2.4, z * r * 0.3, 3, K.d), 45), cyl(r * 0.62, 3, c=K.b, seg=8), tor(r * 0.64, 1, y=2.6, c=K.l, seg=8)]

    def mast(K, h):
        return [box(5, h * 0.4, 8, c=K.b, t=0.3), box(2, h * 0.7, 2.6, y=h * 0.3, c=K.l), box(h * 0.36, 1.4, 2, y=h * 0.66, c=K.d), box(h * 0.22, 1.2, 2, y=h * 0.84, c=K.d), box(1.4, h * 0.16, 5, y=h * 0.8, z=2, c=K.a), K.top(h + 1.6)]

    def tank(K, r):
        return [hul(r * 2, r * 1.1, r, 0, r * 0.6, 0, K.b, shape="hex"), row(3, r * 0.5, lambda z, i: tor(r * 0.56, 1.1, 0, r * 0.6, z, K.l, pitch=90)), box(r * 0.3, 1.2, r * 0.8, y=r * 1.1, c=K.a)]

    def dish(K, r):
        return [box(r * 1.9, 1.4, r * 0.8, c=K.b, pitch=24), row(3, r * 0.6, lambda x, i: box(r * 0.46, 1, r * 0.66, x, 1, 0, K.l, pitch=24)), box(1.6, 4, r * 0.4, y=-1, z=r * 0.4, c=K.d)]

    def arm(K, l):
        return [box(l, 2.6, 3.4, y=-1.4, c=K.b, t=0.1), box(l * 0.2, 3.4, 4.4, l * 0.28, -1.4, 0, K.a), row(3, l * 0.2, lambda x, i: box(1, 1, 3, x - l * 0.16, 1.3, 0, K.l))]

    def rim(K, r):
        return around(8, r, lambda x, z, a: [box(r * 0.6, 4, 2.4, x, 0, z, K.c if int(a) % 90 else K.a, rot=a, t=0.16)])

    def gun(K):
        return [box(11, 5, 10, z=2, c=K.c, t=0.24), tube(1.6, 20, 3, 4, -10, K.d, m=1), tube(1.6, 20, 0, 5, -10, K.l), box(4, 1.6, 4, y=5, z=3, c=K.a), lit(1, 0, 7.4, 3, K.w)]

    def cargo(K, s):
        return [can(s * 0.18, s, -s * 0.2, s * 0.18, 0, K.l, seg=8), can(s * 0.18, s * 0.9, s * 0.2, s * 0.18, 0, K.a, seg=8), can(s * 0.18, s * 0.9, 0, s * 0.46, 0, K.b, seg=8)]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, -d * 0.3), (-w * 0.2, -d * 0.5), (w * 0.5, -d * 0.5), (w * 0.4, d * 0.2), (w * 0.1, d * 0.5), (-w * 0.5, d * 0.5)], 1.6, c=K.c), box(w * 0.7, 0.8, 1.4, y=1, c=K.a)]

    def lamp(K, h):
        return [box(4, 3, 5, c=K.b, t=0.3), box(1.4, h, 2, c=K.l), hul(6, 3.4, 3, 0, h + 1, 0, K.d, shape="wedge"), lit(1.6, 0, h + 1.6, -3, K.g)]

    def wall(K, l):
        return [hul(l, 6, 6, 0, 2, 0, K.c, shape="hex", rot=90), box(l * 0.7, 1, 1.6, y=5, c=K.a)]


def hk_gundeck(K, R):
    return [K.keel(56, 30, 12), row(3, 14, lambda z, i: K.turret(0, z - 4, 12 - i, 1.5)), box(11, 11, 10, y=11, z=20, c=K.l, t=0.2), box(8, 2, 1, y=19, z=15.4, c=K.g, e=0.8), both(beam(12, 4, 14, 25, 0, 20, 2.4, K.d)), both(beam(12, 4, -10, 25, 0, -14, 2.4, K.d))]


def hk_brokenprow(K, R):
    return [at(hul(44, 24, 20, 0, 9, 0, K.c, shape="wedge"), rot=24), at(box(15, 1.4, 1.4, 0, 16, 19, "#1a1516"), rot=24), at(row(4, 6, lambda z, i: tor(10 - i * 0.4, 1.2, 0, 8, 22 + z * 0.2 + i * 2, K.l, pitch=90)), rot=24), at(box(3, 2, 26, y=18, z=-4, c=K.a), rot=24), beam(-20, 0, 6, -6, 12, 4, 2.4, K.d), beam(17, 0, -8, 6, 12, -2, 2.4, K.d), lit(1.5, 4, 21, 6, K.g)]


def hk_bridgetower(K, R):
    return [K.base(20), box(16, 9, 22, y=2, c=K.c, t=0.12), box(12, 9, 15, y=11, z=1, c=K.b, t=0.12), box(17, 5, 9, y=20, z=-2, c=K.l, t=0.1), box(15, 1.6, 0.9, y=22, z=-6.8, c=K.g, e=0.9), box(3, 12, 8, y=25, z=3, c=K.a, t=0.4), both(K.turret(12, 8, 3, 0.8, 50))]


def hk_shellrack(K, R):
    return [box(40, 3, 36, c=K.d), row(5, 7.4, lambda x, i: [can(3, 22, x, 6, 3, K.l if i % 2 else K.b, seg=9), con(3, 9, x, 6, -12.4, K.a, r2=0.4, seg=9)]), row(2, 14, lambda z, i: box(42, 3, 3, 0, 8, z + 3, K.d)), both(box(3, 12, 30, 20, 0, 2, K.c))]


# ---------------------------------------------------------------------------------------------------- the forge's laboratory
@world
class Lb(Kit):
    """The laboratory: pans, flasks and valves of enamel and copper, tables with a rim, everything joined by bent pipes."""
    c, d, l, a, b, g, w = "#8a8478", "#3a3230", "#b4a890", "#b86a3c", "#6a4a40", "#9affc0", "#ff7040"

    def table(K, w, d, h=5, x=0, z=0, rot=0, c=None):
        return at([box(w, h, d, c=K.d, t=0.05), box(w, 1.2, d, y=h, c=c or K.c), row(2, d - 1.4, lambda q, i: box(w, 1, 1.4, 0, h + 1.2, q, K.l)), both(box(1.4, 1, d, w / 2 - 0.7, h + 1.2, 0, K.l))], x, z, rot=rot)

    def flask(K, r, x=0, z=0, y=0, c=None):
        return [sph(0, x, y + r * 0.8, z, c or "#4f9a7a", 0.12, rx=r, ry=r * 0.8, rz=r), cyl(r * 0.3, r * 1.1, x, y + r * 1.4, z, K.l, seg=8), tor(r * 0.36, 0.7, x, y + r * 2.5, z, K.a, seg=8)]

    def bend(K, x1, z1, x2, z2, y, t=1.8, c=None):
        """A pipe with one corner."""
        return [can(t, abs(x2 - x1) + t, (x1 + x2) / 2, y, z1, c or K.a, rot=90, seg=8), can(t, abs(z2 - z1) + t, x2, y, (z1 + z2) / 2, c or K.a, seg=8), sph(t * 1.3, x2, y, z1, K.l, seg=8)]

    def house(K, w, d, h=14):
        return [K.table(w * 0.94, d * 0.9, h * 0.4), K.flask(w * 0.16, -w * 0.24, d * 0.16, h * 0.46), K.flask(w * 0.1, -w * 0.28, -d * 0.24, h * 0.46, "#a87a3c"), cyl(w * 0.14, h * 0.6, w * 0.24, h * 0.44, d * 0.18, K.b, seg=10), cyl(w * 0.1, 0.8, w * 0.24, h * 1.04, d * 0.18, K.g, 0.5, seg=10), K.bend(-w * 0.24, d * 0.16, w * 0.24, -d * 0.24, h * 0.7), box(w * 0.2, 2, d * 0.14, w * 0.02, h * 0.5, -d * 0.3, K.l)]

    def hut(K, r, h=12):
        return [K.table(r * 1.7, r * 1.6, h * 0.36), K.flask(r * 0.5, -r * 0.2, r * 0.1, h * 0.46), cyl(r * 0.24, h * 0.6, r * 0.5, h * 0.4, -r * 0.3, K.b, seg=8)]

    def base(K, r):
        return [cyl(r, 2, c=K.d, seg=10), tor(r * 0.92, 1.2, y=2.2, c=K.l), tor(r * 0.5, 0.8, y=2.2, c=K.a)]

    def mast(K, h):
        return [cyl(5, 3, c=K.b, seg=8), cyl(1.4, h, c=K.l, seg=8), row(3, h * 0.2, lambda y, i: [can(1.1, h * 0.24, h * 0.1 * (1 if i % 2 else -1), h * 0.5 + y, 0, K.a, rot=90, seg=8), sph(2.4, h * 0.2 * (1 if i % 2 else -1), h * 0.5 + y, 0, "#4f9a7a", 0.2, seg=8)]), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 0.9, r * 0.6, c=K.c, r2=r, seg=10), tor(r, 1.4, y=r * 0.6, c=K.l), cyl(r * 0.86, 0.8, y=r * 0.56, c="#3f7a62", e=0.15), can(1.4, r * 1.1, r * 0.6, r * 0.7, 0, K.a, rot=90, seg=8), tor(r * 0.26, 0.9, r * 1.0, r * 0.7, 0, K.a, roll=90, seg=8)]

    def dish(K, r):
        return [cyl(r * 0.6, 3, y=-2.4, c=K.c, r2=r, pitch=20), tor(r, 1, y=0.6, c=K.a, pitch=20), sph(r * 0.24, 0, 1, 0, K.g, 0.5, seg=8)]

    def arm(K, l):
        return [can(1.7, l, c=K.a, rot=90, seg=9), row(3, l * 0.4, lambda x, i: can(2.5, 2, x, 0, 0, K.l, rot=90, seg=9)), tor(2.8, 0.7, l * 0.2, 3, 0, K.b, seg=8)]

    def rim(K, r):
        return [tor(r, 1.6, y=3, c=K.a), around(6, r, lambda x, z, a: cyl(2.6, 5, x, 0, z, K.l if int(a) % 120 else K.b, seg=8))]

    def gun(K):
        return [K.flask(5, 0, 3, 1), can(2.4, 12, 0, 4, -6, K.b, seg=10), con(3.4, 6, 0, 4, -14, K.a, r2=1.6, rot=180), both(cyl(1.2, 7, 5, 0, 1, K.l, seg=8)), lit(1.1, 0, 4, -16, K.g)]

    def cargo(K, s):
        return [cyl(s * 0.2, s * 0.5, -s * 0.22, 0, 0, K.b, seg=8), cyl(s * 0.2, s * 0.4, s * 0.22, 0, -s * 0.1, K.c, seg=8), cyl(s * 0.2, s * 0.44, 0, 0, s * 0.3, K.a, seg=8), row(2, s * 0.44, lambda x, i: cyl(s * 0.13, 0.8, x, s * (0.5 - i * 0.1), -i * s * 0.1, K.g, 0.35, seg=8))]

    def sheet(K, w, d):
        return [box(w, 1, d, c=K.c), row(3, w * 0.3, lambda x, i: cyl(w * 0.1, 1.2, x, 0.6, 0, ["#4f9a7a", K.a, "#4f9a7a"][i], 0.12, seg=9))]

    def lamp(K, h):
        return [cyl(3, 2, c=K.b, seg=8), cyl(1, h, c=K.l, seg=6), K.flask(2.6, 0, 0, h - 1, K.g)]

    def wall(K, l):
        return [can(1.6, l, 0, 5, 0, K.a, rot=90, seg=8), can(1.6, l, 0, 2, 1.4, K.l, rot=90, seg=8), row(3, l * 0.4, lambda x, i: box(2, 7, 4.4, x, 0, 0.6, K.d))]


def lb_heartvalve(K, R):   # a valve as big as a house, two chambers
    return [both(sph(0, 13, 9, 4, K.b, rx=13, ry=10, rz=17)), can(6, 24, 0, 12, -17, K.a, seg=12), can(4.6, 1, 0, 12, -29.2, K.g, 0.6, seg=10), both(can(4, 22, 9, 15, 17, K.l, rot=24, seg=10)), tor(9, 1.8, y=19, c=K.a), box(17, 1.2, 1.6, y=19, c=K.l), box(1.6, 1.2, 17, y=19, c=K.l), row(3, 7, lambda z, i: both(tor(12 - abs(i - 1) * 2, 0.8, 13, 9, z + 4, K.a, pitch=90)))]


def lb_distillery(K, R):
    return [K.table(44, 40, 4), row(3, 13, lambda x, i: K.flask(5.4 - i * 0.6, x, 9 - i % 2 * 4, 5, ["#4f9a7a", "#a87a3c", "#6a6aa8"][i])), row(4, 1.8, lambda q, i: tor(6 - i * 1.2, 0.9, 10, 7 + i * 2, -10, K.a)), K.bend(-13, 5, 0, -10, 11), cyl(6, 9, -11, 4, -10, K.b, seg=10), cyl(4, 0.8, -11, 13, -10, K.g, 0.5, seg=10)]


def lb_petri(K, R):
    return [around(5, 14, lambda x, z, a: [cyl(8, 2.4, x, 0, z, K.l, seg=10), cyl(7, 0.6, x, 2.4, z, ["#3f7a62", "#8a5a3c", "#3f6a7a", "#7a7a3c", "#6a4a7a"][int(a) // 72], 0.1), around(3, 3, lambda px, pz, b: sph(1.2, x + px, 3, z + pz, K.g, 0.35, seg=8), a)]), cyl(5, 9, c=K.b, seg=8), sph(3, y=10, c=K.g, e=0.6)]


def lb_notewall(K, R):   # tiles with formulas in lines of light
    return [box(48, 3, 44, c=K.d), row(3, 15, lambda x, i: row(3, 13, lambda z, j: [box(13, 3 + (i * 2 + j) % 3 * 2, 11, x, 2, z, K.c if (i + j) % 2 else K.b, t=0.06), row(2 + (i + j) % 2, 3, lambda q, k: box(8 - k * 2, 0.6, 1, x, 5 + (i * 2 + j) % 3 * 2, z + q, K.g, 0.45))]))]


# ---------------------------------------------------------------------------------------------------- the written glass
@world
class Wr(Kit):
    """The written glass: dark steles bent like script, one lit line down each; rooms are the spaces between the letters."""
    c, d, l, a, b, g, w = "#3a3444", "#1c1a24", "#6a6478", "#5a2e4a", "#2c3c4a", "#ff7a50", "#ffd080"

    def glyph(K, h, x=0, z=0, rot=0, s=1.0, kind=0, c=None):
        """One letter of the makers' hand, standing."""
        c = c or [K.c, K.b, K.a][kind % 3]
        P = [[box(3, h, 17, 0, 0, 0, c), box(10, h * 0.8, 3, 4, 0, -7, c), box(1, 0.8, 15, 0, h, 0, K.g, 0.7)],
             [box(3, h, 13, -4, 0, 2, c, rot=16), box(3, h * 0.9, 13, 4, 0, 2, c, rot=-16), box(1, 0.8, 11, -4, h, 2, K.g, 0.7, rot=16)],
             [box(13, h, 3, 0, 0, -5, c), box(3, h * 0.7, 10, -5, 0, 1, c), box(9, h * 0.8, 3, 1, 0, 6, c), box(11, 0.8, 1, 0, h, -5, K.g, 0.7)]][kind % 3]
        return at(P, x, z, rot=rot, s=s)

    def house(K, w, d, h=17):
        s = min(w, d) / 40.0
        return [box(w * 0.98, 2, d * 0.98, c=K.d), K.glyph(h, -w * 0.24, d * 0.16, 0, s * 1.1, 0), K.glyph(h * 0.8, w * 0.22, d * 0.2, 0, s * 1.1, 1), K.glyph(h * 0.7, -w * 0.2, -d * 0.28, 0, s, 2), K.glyph(h * 0.9, w * 0.24, -d * 0.22, 90, s, 0), lit(1.4, 0, 3, 0, K.w)]

    def hut(K, r, h=14):
        return [cyl(r, 1.6, c=K.d, seg=8), K.glyph(h, 0, 0, 0, r / 10.0, 1), K.glyph(h * 0.6, 0, -r * 0.4, 0, r / 14.0, 2)]

    def base(K, r):
        return [box(r * 1.7, 2.6, r * 1.7, c=K.d, t=0.06), row(3, r * 0.5, lambda z, i: box(r * (1.2 - i % 2 * 0.4), 0.7, 1, 0, 2.6, z, K.g, 0.5))]

    def mast(K, h):
        return [box(3.4, h, 6, c=K.c, t=0.3), box(h * 0.24, 3, 3, h * 0.1, h * 0.7, 0, K.a), box(h * 0.2, 3, 3, -h * 0.08, h * 0.5, 0, K.b), box(1, h * 0.7, 0.8, y=h * 0.2, z=-3, c=K.g, e=0.7), K.top(h + 1)]

    def tank(K, r):
        return [box(r * 1.6, r * 0.9, r * 1.6, c=K.b, t=0.1), box(r * 1.1, 0.8, r * 1.1, y=r * 0.9, c="#7a2c20", e=0.25), around(4, r * 0.8, lambda x, z, a: box(3, r * 1.2, r * 0.9, x, 0, z, K.c, rot=a + 90))]

    def dish(K, r):
        return [plt([(-r * 0.4, -r), (r * 0.4, -r), (r * 0.8, r * 0.7), (-r * 0.8, r * 0.7)], 1.6, c=K.c, pitch=24), row(3, r * 0.44, lambda z, i: box(r * (0.6 + i * 0.3), 0.7, 1, 0, 1.4 - z * 0.4, z, K.g, 0.5, pitch=24))]

    def arm(K, l):
        return [box(l, 2.6, 2.6, y=-1.3, c=K.c), box(l * 0.8, 0.7, 0.9, y=1.3, c=K.g, e=0.6), both(box(2.6, 2.6, 8, l * 0.36, -1.3, 2, K.a))]

    def rim(K, r):
        return around(8, r, lambda x, z, a: [box(r * 0.5 if int(a) % 90 else 2.6, 6 + int(a) % 4, 2.6 if int(a) % 90 else r * 0.3, x, 0, z, K.c if int(a) % 135 else K.a, rot=a)])

    def gun(K):
        return [box(11, 5, 4, z=3, c=K.c), box(4, 6, 12, z=0, c=K.a), box(1.2, 0.8, 11, y=6, c=K.g, e=0.7), tube(1.5, 14, 0, 3.4, -12, K.l), both(box(2.4, 5, 8, 5, 0, 0, K.b)), lit(1, 0, 3.4, -18, K.w)]

    def cargo(K, s):
        return [box(s * 0.24, s * 0.4, s * 0.9, -s * 0.16, 0, 0, K.c), box(s * 0.6, s * 0.34, s * 0.24, s * 0.1, 0, -s * 0.24, K.b), box(s * 0.08, 0.7, s * 0.7, -s * 0.16, s * 0.4, 0, K.g, 0.6)]

    def sheet(K, w, d):
        return [box(w, 1, d, c=K.b), row(4, d * 0.22, lambda z, i: box(w * (0.8 - i % 2 * 0.3), 0.6, 0.9, -i % 2 * w * 0.1, 0.9, z, K.g, 0.45))]

    def lamp(K, h):
        return [box(5, 1.4, 5, c=K.d), box(2, h, 2, c=K.c), box(6, 2, 2, 2, h, 0, K.c), box(4, 0.8, 1, 2, h + 2, 0, K.g, 1)]

    def wall(K, l):
        return [box(l, 6, 2.4, c=K.c), row(3, l * 0.32, lambda x, i: box(2.4, 5, 6, x, 0, i % 2 * 3 - 1.5, K.a if i == 1 else K.b)), box(l * 0.8, 0.7, 0.9, y=6, c=K.g, e=0.5)]


def wr_sentence(K, R):
    return [box(50, 1.6, 18, c=K.d), row(5, 10, lambda x, i: K.glyph(15 - i % 2 * 5, x, 0, 0, 0.78, i))]


def wr_coil(K, R):   # a text that runs inwards
    return [cyl(29, 1.6, c=K.d, seg=12), row(17, 1, lambda q, i: at(box(9.6 - i * 0.3, 9 + i * 0.9, 3, 0, 1, -(25 - i * 1.3), [K.c, K.b, K.c, K.a][i % 4]), rot=i * 32)), row(17, 1, lambda q, i: at(box(7.6 - i * 0.3, 0.7, 1, 0, 10 + i * 0.9, -(25 - i * 1.3), K.g, 0.55), rot=i * 32))]


def wr_seedline(K, R):
    return [row(3, 15, lambda x, i: [box(5, 1.6, 42, x, 0, 0, K.d), row(6, 7, lambda z, j: [cry(2, 9 + (i + j) % 3 * 3, x, 5, z, K.b if (i + j) % 3 else K.a, 0.05, seg=4, pitch=80)]), box(1, 0.7, 40, x + 3, 1.2, 0, K.g, 0.5)])]


# ---------------------------------------------------------------------------------------------------- the anchor chains
@world
class Ac(Kit):
    """The ring's anchor: links as big as houses; people live in the eyes of the chain and in the shackles' bolts."""
    c, d, l, a, b, g, w = "#5c5054", "#2a2428", "#8e8078", "#b0502c", "#44506a", "#ffb870", "#ff5040"

    def link(K, r, t, x=0, y=0, z=0, rot=0, flatly=True, c=None):
        """One link, long along z: two bends and two bars."""
        P = [both(can(t, r * 1.3, r * 0.6, 0, 0, c or K.c, seg=9)), tor(r * 0.6, t, 0, 0, -r * 0.65, c or K.c), tor(r * 0.6, t, 0, 0, r * 0.65, c or K.c)]
        if not flatly: P = [box(t * 1.8, r * 1.2, r * 2.3, 0, -r * 0.6, 0, c or K.b, t=0.3)]
        return at(P, x, z, y, rot=rot)

    def bolt(K, r, h, x=0, z=0, y=0, c=None):
        return [cyl(r, h, x, y, z, c or K.l, seg=6), cyl(r * 0.6, h * 0.4, x, y + h, z, K.d, seg=8)]

    def house(K, w, d, h=13):
        r = min(w, d) * 0.5
        return [K.link(r * 0.84, 4, 0, 5, 0, 0), K.bolt(r * 0.36, h * 0.9, 0, 0), box(r * 1.9, 3, r * 0.34, y=1, c=K.d), both(K.bolt(r * 0.18, h * 0.7, r * 0.88, 0, 0, K.a)), row(2, r * 1.3, lambda z, i: lit(1.4, 0, 9, z, K.g)), box(r * 0.3, 2, r * 0.5, y=h * 0.9, c=K.b)]

    def hut(K, r, h=12):
        return [K.bolt(r * 0.8, h * 0.7), tor(r * 0.9, 1.6, y=2, c=K.c), lit(1.2, 0, h * 0.4, -r * 0.84, K.g)]

    def base(K, r):
        return [cyl(r * 0.8, 3, c=K.d, seg=6), tor(r * 0.9, 2, y=2, c=K.c), around(6, r * 0.62, lambda x, z, a: cyl(r * 0.12, 1.4, x, 3, z, K.l, seg=6))]

    def mast(K, h):
        return [K.bolt(4, h * 0.3), row(4, h * 0.17, lambda y, i: tor(h * 0.08, 1.2, 0, h * 0.62 + y, 0, K.c if i % 2 else K.l, pitch=90, rot=i * 90, seg=8)), K.top(h + 1.6)]

    def tank(K, r):
        return [can(r * 0.62, r * 1.9, 0, r * 0.66, 0, K.b, seg=6), cyl(r * 0.24, r * 0.3, y=r * 1.2, c=K.l, seg=6), row(2, r * 1.1, lambda z, i: tor(r * 0.64, 1.5, 0, r * 0.66, z, K.c, pitch=90))]

    def dish(K, r):
        return [tor(r * 0.86, 1.8, c=K.c, pitch=26), plt(ngon(6, r * 0.7), 1.2, y=-0.4, c=K.l, pitch=26), sph(1.7, 0, 3, 0, K.g, 0.7, seg=8)]

    def arm(K, l):
        return [row(4, l * 0.25, lambda x, i: tor(l * 0.13, 1.4, x, 0, 0, K.c if i % 2 else K.l, roll=0 if i % 2 else 70, seg=8))]

    def rim(K, r):
        return around(10, r, lambda x, z, a: [tor(r * 0.2, 1.3, x, 2.4, z, K.c, seg=8) if int(a) % 72 else box(r * 0.4, 4.4, 2, x, 0, z, K.l, rot=a)])

    def gun(K):
        return [K.bolt(6, 5, 0, 2), tube(2.2, 16, 0, 3.6, -10, K.d), tor(3.4, 1.2, 0, 3.6, -9, K.a, pitch=90, seg=8), tor(3.2, 1, 0, 3.6, -14, K.c, pitch=90, seg=8), lit(1, 0, 8, 2, K.w)]

    def cargo(K, s):
        return [tor(s * 0.3, s * 0.1, -s * 0.1, s * 0.1, 0, K.c, seg=8), tor(s * 0.3, s * 0.1, s * 0.12, s * 0.28, s * 0.1, K.l, pitch=20, seg=8), cyl(s * 0.14, s * 0.3, s * 0.36, 0, -s * 0.3, K.a, seg=6)]

    def sheet(K, w, d):
        return [box(w, 1.6, d, c=K.c), row(2, w * 0.8, lambda x, i: row(2, d * 0.76, lambda z, j: cyl(1.4, 1, x, 1.2, z, K.l, seg=6)))]

    def lamp(K, h):
        return [K.bolt(3, 3), beam(0, 0, 0, 0, h, 0, 1.2, K.l), tor(2.6, 1, y=h + 1, c=K.a, pitch=90, seg=8), lit(1.6, y=h + 1, c=K.g)]

    def wall(K, l):
        return [row(5, l * 0.2, lambda x, i: tor(l * 0.12, 1.6, x, 2.4, 0, K.c if i % 2 else K.b, roll=0 if i % 2 else 64, seg=8))]


def ac_greatlink(K, R):
    return [K.link(27, 5, 0, 7, 3, 0), row(3, 1, lambda q, i: K.bolt(4.4, 14 - abs(q) * 3, q * 7, 3, 3, [K.a, K.l, K.b][i])), at(K.link(15, 4, 0, 12, -26, 0, False)), both(lit(1.5, 16, 12, 3, K.g)), box(20, 3, 40, z=3, c=K.d)]


def ac_shackle(K, R):
    return [tor(15, 4, y=6, z=5, c=K.c), box(46, 7, 9, y=2, z=-13, c=K.l), both(K.bolt(6, 11, 19, -13, 0, K.a)), can(4, 52, 0, 9, -13, K.d, rot=90, seg=6), K.bolt(6, 9, 0, 6, 1, K.b), lit(1.5, 0, 14, 6, K.g)]


def ac_forge(K, R):   # a link on the anvil, still hot at the weld
    return [box(36, 6, 24, c=K.d), at([both(can(3, 18, 8, 9, 0, K.c, seg=9)), tor(8, 3, 0, 9, 9, K.c), tor(8, 3, 0, 9, -9, "#c8481c", 0.55)], rot=70), both(beam(20, 0, 12, 16, 28, 4, 3, K.l)), box(36, 4, 7, y=27, z=4, c=K.a), box(9, 9, 9, y=17, z=3, c=K.b), lit(1.4, 0, 32, 4, K.g)]
