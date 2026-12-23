"""The peoples of the grounds that are another place than their base theme (places.py says which), part one's: how they build
(a Kit, see kit.py) and what only they have (`xx_name`, see special1.py). The first four stand on grounds all parts have."""
from kit import *
from schemes import missile, spinning, legs


# ---------------------------------------------------------------------------------------------------- lava
@world
class Lv(Kit):
    """Lava fields: six-sided basalt columns of all heights, pale heat shields leaned over them, everything off the ground."""
    c, d, l, a, b, g, w = "#4a4446", "#2a2528", "#8c8078", "#b8743a", "#64544a", "#ff7a30", "#ffc040"

    def cols(K, spots, r, y=0):
        return [cyl(r, h, x, y, z, [K.c, K.d, K.b][i % 3], seg=6) for i, (x, z, h) in enumerate(spots)]

    def shield(K, w, d, x=0, y=0, z=0, lean=-20, rot=0, c=None):
        return at(box(w, 1.4, d, 0, 0, 0, c or K.l, pitch=lean), x, z, y, rot=rot)

    def house(K, w, d, h=14):
        r = min(w, d) * 0.19
        return [K.cols([(-w * 0.3, -d * 0.22, h * 0.7), (-w * 0.3, d * 0.2, h), (w * 0.02, 0, h * 0.8), (w * 0.02, d * 0.34, h * 0.6), (w * 0.31, d * 0.2, h * 0.9), (w * 0.31, -d * 0.2, h * 0.5), (0, -d * 0.36, h * 0.5)], r),
                K.shield(w * 0.8, d * 0.3, 0, h + 3, d * 0.1, -16), K.shield(w * 0.5, d * 0.24, -w * 0.1, h, -d * 0.26, -16, 0, K.a), cyl(r * 0.5, 0.8, w * 0.31, h * 0.5, -d * 0.2, K.g, 0.8, seg=6)]

    def hut(K, r, h=12):
        return [K.cols([(0, r * 0.2, h * 0.8), (-r * 0.6, -r * 0.4, h * 0.5), (r * 0.6, -r * 0.3, h * 0.6)], r * 0.56), K.shield(r * 1.7, r * 1.2, 0, h, 0, -18), lit(1.1, 0, h * 0.5, -r, c=K.g)]

    def base(K, r):
        return [cyl(r * 1.06, 3, c=K.d, seg=6), around(3, r * 0.92, lambda x, z, a: cyl(r * 0.3, 4.6, x, 0, z, K.b, seg=6), 30)]

    def mast(K, h):
        return [cyl(4, h * 0.4, c=K.c, seg=6), cyl(2, h * 0.6, y=h * 0.4, c=K.d, seg=6), K.shield(h * 0.3, h * 0.2, 0, h * 0.8, 0, -34), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r, r * 1.1, c=K.b, seg=6), cyl(r * 0.76, 1, y=r * 1.1, c=K.d, seg=6), around(3, r * 0.98, lambda x, z, a: box(r * 0.8, r * 1.3, 1.2, x, 0, z, K.l, rot=a, pitch=-8), 30), cyl(r * 0.3, 1, y=r * 1.2, c=K.g, e=0.5, seg=6)]

    def dish(K, r):
        return [plt(ngon(6, r), 1.6, c=K.l, pitch=26), plt(ngon(6, r * 0.6), 1, y=1.2, c=K.d, pitch=26), lit(1.2, 0, r * 0.5, -r * 0.2, K.w)]

    def arm(K, l):
        return [box(l, 2.6, 2.6, y=-1.3, c=K.b), row(3, l * 0.36, lambda x, i: box(l * 0.2, 1, 5.4, x, 1.4, 0, K.l, roll=8))]

    def rim(K, r):
        return around(12, r, lambda x, z, a: cyl(r * 0.2, 2 + int(a) % 4 * 1.3, x, 0, z, K.c if int(a) % 60 else K.b, seg=6))

    def gun(K):
        return [cyl(6, 6, c=K.c, seg=6), K.shield(12, 7, 0, 7.5, 1, -26), tube(1.6, 16, 0, 3.4, -10, K.d), cyl(2.6, 0.8, 0, 6, 0, K.g, 0.6, seg=6)]

    def cargo(K, s):
        return [cyl(s * 0.36, s * 0.5, -s * 0.12, 0, 0, K.b, seg=6), cyl(s * 0.3, s * 0.3, s * 0.34, 0, s * 0.2, K.a, seg=6)]

    def sheet(K, w, d):
        return [row(3, w * 0.34, lambda x, i: box(w * 0.32, 1, d, x, -0.4, 0, K.l if i % 2 else K.b, roll=8))]

    def lamp(K, h):
        return [cyl(3.4, 3, c=K.c, seg=6), cyl(1.2, h, c=K.d, seg=6), K.shield(6, 5, 0, h + 2, 0, -24), sph(1.7, y=h, c=K.g, e=1, seg=8)]

    def wall(K, l):
        return [row(5, l / 5, lambda x, i: cyl(l * 0.13, 4 + i * 7 % 5, x, 0, 0, K.c if i % 2 else K.b, seg=6))]


def lv_causeway(K, R):   # a street of columns, a lava stream under it
    return [box(12, 0.8, 56, c="#c8481c", e=0.35, rot=14), row(7, 8, lambda x, i: row(2, 9, lambda z, j: cyl(5, 6 + (i * 3 + j * 5) % 4 * 1.4, x + j * 4 - 2, 0, z, [K.c, K.b, K.d][(i + j) % 3], seg=6))), K.shield(16, 12, -18, 15, 0, -20), K.shield(16, 12, 17, 15, 0, 20), row(3, 16, lambda x, i: lit(1.2, x, 12, -9, K.g))]


def lv_heatwall(K, R):   # shields in a half ring, the huts behind them
    return [around(7, 24, lambda x, z, a: [K.shield(13, 11, x, 9, z, -52, a), cyl(2, 12, x * 0.86, 0, z * 0.86, K.d, seg=6)], -100, 200), at(K.hut(8, 13), -8, 8), at(K.hut(7, 10), 9, 11, rot=40), cyl(5, 1, c=K.g, e=0.5, seg=6)]


def lv_steamtap(K, R):
    return [cyl(16, 4, c=K.d, seg=6), cyl(9, 16, y=3, c=K.c, seg=6, r2=6), cyl(5, 0.8, y=19, c=K.g, e=0.6, seg=6), around(3, 15, lambda x, z, a: [can(2, 13, x * 0.7, 8, z * 0.7, K.a, rot=a, seg=8), cyl(4.4, 11, x * 1.16, 0, z * 1.16, K.l, seg=6)])]


def lv_forgeisle(K, R):
    return [cyl(29, 4, c=K.d, seg=6), K.cols([(-16, 6, 14), (-9, 17, 20), (6, 18, 16), (17, 8, 11), (-17, -8, 9)], 8, 3), cyl(11, 3, y=4, z=-6, c=K.b, seg=6), cyl(8, 1, y=7, z=-6, c="#d8501c", e=0.55, seg=6), beam(-9, 24, 17, 5, 15, -8, 2.4, K.a), K.shield(26, 13, 8, 23, 15, -14), lit(1.5, 17, 15, 8, K.g)]


def lv_shardfence(K, R):
    return [row(5, 5, lambda x, i: cry(2, 11 + i % 2 * 4, x, 5, 0, K.d, 0.06, seg=5, pitch=72, rot=i * 40)), box(24, 1, 5, c="#c8481c", e=0.25)]


# ---------------------------------------------------------------------------------------------------- storm
@world
class Sm(Kit):
    """The storm sea: limpets. Everything is a low shell with its back to the wind (+z), chained down at four corners."""
    c, d, l, a, b, g, w = "#46606c", "#263640", "#7f98a0", "#c8b040", "#54685c", "#90e8ff", "#ff5040"

    def limpet(K, r, h, x=0, z=0, c=None, long=1.3):
        return [sph(0, x, 0, z, c or K.c, rx=r, ry=h, rz=r * long), row(3, 1, lambda q, i: at(fin(h * 0.34, r * long * 1.1, r * long * 0.4, 0, h * 0.72, 0, K.l, t=1), x + q * r * 0.42, z, -abs(q) * h * 0.16))]

    def house(K, w, d, h=13):
        return [K.limpet(w * 0.3, h, -w * 0.18, d * 0.06, K.c, d / w * 1.45), K.limpet(w * 0.24, h * 0.7, w * 0.25, -d * 0.04, K.b, d / w * 1.4),
                around(4, 1, lambda x, z, a: [beam(x * w * 0.7, 0.6, z * d * 0.7, x * w * 0.3, h * 0.5, z * d * 0.3, 1.2, K.d), box(5, 2.6, 5, x * w * 0.7, 0, z * d * 0.7, K.a)], 45), row(3, d * 0.16, lambda z, i: lit(1.2, w * 0.05, h * 0.42, z, K.g))]

    def hut(K, r, h=9):
        return [sph(0, c=K.c, rx=r, ry=h * 0.9, rz=r * 1.2), fin(h * 0.4, r * 2, r * 0.6, y=h * 0.7, c=K.l), both(box(2.6, 2, 2.6, r * 0.95, 0, r * 0.7, K.a)), lit(1.2, 0, h * 0.4, -r * 1.05, K.g)]

    def base(K, r):
        return [cyl(r, 3, c=K.d, r2=r * 0.7), around(4, r * 1.02, lambda x, z, a: box(r * 0.26, 3.4, r * 0.26, x, 0, z, K.a, rot=a), 45)]

    def mast(K, h):
        return [fin(h, h * 0.3, h * 0.06, z=h * 0.05, c=K.l, sweep=h * 0.12, t=2), both(beam(h * 0.24, 0, h * 0.1, 0.5, h * 0.7, h * 0.05, 0.7, K.d)), sph(2, y=h * 1.0, z=h * 0.1, c=K.g, e=0.8, seg=8)]

    def tank(K, r):
        return [sph(0, y=r * 0.3, c=K.b, rx=r * 0.86, ry=r * 0.8, rz=r * 1.1), row(2, r * 0.9, lambda z, i: tor(r * 0.82, 0.9, 0, r * 0.3, z, K.d, pitch=90)), cyl(r * 0.2, 2, y=r, c=K.a, seg=8)]

    def dish(K, r):
        return [dom(r, c=K.l, ry=r * 0.5, pitch=14), dom(r * 0.5, y=r * 0.4, c=K.d, ry=r * 0.24), lit(1.2, y=r * 0.7, c=K.w)]

    def arm(K, l):
        return [hul(l, 4, 2.6, c=K.l, shape="tear", rot=90), box(l * 0.5, 0.8, 1, y=1.4, c=K.a)]

    def rim(K, r):
        return around(8, r, lambda x, z, a: sph(0, x, 0, z, K.d if int(a) % 90 else K.a, rx=r * 0.26, ry=3.4, rz=r * 0.14, rot=a))

    def gun(K):
        return [sph(0, y=3, z=2, c=K.c, rx=6, ry=5, rz=8), fin(4, 10, 3, y=6, z=3, c=K.l), tube(1.5, 15, 2.2, 3.6, -10, K.d, m=1), lit(1, 0, 6, -5, K.g)]

    def cargo(K, s):
        return [sph(0, c=K.b, rx=s * 0.36, ry=s * 0.4, rz=s * 0.52), box(s * 0.86, 1, s * 0.12, y=s * 0.3, c=K.a)]

    def sheet(K, w, d):
        return [hul(d, w, 1.6, c=K.l, shape="tear"), box(0.9, 1, d * 0.8, y=0.6, c=K.d)]

    def lamp(K, h):
        return [sph(0, c=K.d, rx=4, ry=3, rz=5), fin(h, 4, 1.6, z=0.6, c=K.l, sweep=1), sph(2, y=h, z=1, c=K.g, e=1, seg=8)]

    def wall(K, l):
        return [row(4, l / 4, lambda x, i: hul(9, l * 0.2, 6, x, 1, 0, K.c if i % 2 else K.b, shape="tear"))]


def sm_rodfield(K, R):   # lightning rods over a common shell
    return [K.limpet(15, 7, 0, 2, K.c), around(5, 19, lambda x, z, a: [cyl(1.2, 24 + int(a) % 5 * 2, x, 0, z, K.l, seg=6), sph(2.2, x, 25 + int(a) % 5 * 2, z, K.g, 0.7, seg=8), beam(x, 20, z, x * 0.2, 7, z * 0.2, 0.8, K.a)])]


def sm_breakwater(K, R):
    return [around(9, 24, lambda x, z, a: [hul(15, 9, 12, x, 3, z, K.c if int(a) % 40 else K.b, shape="tear", rot=a)], -110, 220), at(K.hut(8, 11), 0, 6), at(K.mast(26), -11, 12), box(3, 1, 20, y=0.6, z=14, c=K.a)]


def sm_diver(K, R):   # a bell on chains, ready to go down
    return [K.base(20), both(beam(17, 2, 0, 5, 26, 0, 2.4, K.l)), dom(10, y=8, c=K.c, ry=12), tor(10, 1.4, y=8, c=K.a), around(4, 9.4, lambda x, z, a: sph(1.8, x, 12, z, K.g, 0.7, seg=8), 45), box(13, 2, 3, y=26, c=K.d)]


def sm_windkeel(K, R):   # three keels in a row that turn the wind into light
    return [row(3, 17, lambda x, i: [sph(0, x, 0, (i % 2) * 6 - 3, K.d, rx=7, ry=5, rz=19), fin(17, 26, 9, x, 4, (i % 2) * 6 - 3, K.l if i != 1 else K.c, sweep=8, t=2), sph(1.9, x, 19, (i % 2) * 6 + 5, K.g, 0.9, seg=8)]), box(46, 2, 3, y=2, z=8, c=K.a)]


def sm_chainblock(K, R):
    return [box(9, 6, 9, c=K.b, t=0.3), tor(3.4, 1.2, 0, 7, 0, K.a, pitch=70, seg=8), tor(3, 1, 0, 3, -7, K.l, pitch=20, seg=8), tor(3, 1, 1, 1.4, -11, K.l, pitch=80, seg=8)]


# ---------------------------------------------------------------------------------------------------- river
@world
class Rv(Kit):
    """River folk: long houses of reed on stilts, thatch combed to both sides, wheels, weirs, woven traps."""
    c, d, l, a, b, g, w = "#8a7a48", "#4a3c26", "#a89a68", "#3f8a78", "#6a4f30", "#ffd070", "#ff6040"

    def stilts(K, w, d, h):
        return around(4, 1, lambda x, z, a: cyl(1.1, h, math.copysign(w / 2, x), 0, math.copysign(d / 2, z), K.d, seg=6), 45)

    def thatch(K, w, d, y, h, c=None):
        return [gable(w, d, y, h, c or K.c, 2, t=2.4), can(1.6, d + 5, 0, y + h + 0.4, 0, K.d, seg=6), row(max(2, int(d / 9)), 8, lambda z, i: box(w * 0.5, 1, 1, 0, y + h * 0.8, z, K.l))]

    def house(K, w, d, h=14):
        return [box(w * 0.96, 1.6, d * 0.96, y=4, c=K.b), K.stilts(w * 0.9, d * 0.9, 6), at(K.thatch(w * 0.5, d * 0.8, h * 0.62, h * 0.42), -w * 0.18, d * 0.04), at(K.thatch(w * 0.32, d * 0.44, h * 0.55, h * 0.3, K.l), w * 0.28, d * 0.16),
                box(w * 0.2, 1, d * 0.3, w * 0.28, 5.6, -d * 0.28, K.a), lit(1.3, w * 0.12, 8, -d * 0.42, K.g), lit(1.3, -w * 0.4, 8, -d * 0.44, K.g)]

    def hut(K, r, h=12):
        return [K.stilts(r * 1.3, r * 1.3, 5), cyl(r * 0.86, h * 0.4, y=4, c=K.b, seg=8), cyl(r * 1.2, h * 0.5, y=4 + h * 0.35, c=K.c, seg=9, r2=r * 0.16), tor(r * 0.7, 0.8, y=4 + h * 0.56, c=K.l, seg=9), lit(1.2, 0, 7, -r * 1.1, K.g)]

    def base(K, r):
        return [row(5, r * 0.4, lambda x, i: box(r * 0.36, 1.4, r * 1.9 - abs(i - 2) * r * 0.24, x, 1.6, 0, K.b if i % 2 else K.l)), K.stilts(r * 1.3, r * 1.3, 4)]

    def mast(K, h):
        return [cyl(1.4, h, c=K.b, seg=6), row(3, h * 0.16, lambda y, i: [box(h * (0.34 - i * 0.07), 1, 1, 0, h * 0.7 + y, 0, K.d, rot=i * 60)]), plt([(0, -1), (h * 0.34, 1), (0, 3)], 0.7, y=h * 0.9, c=K.a, s="plain"), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 0.8, r * 1.2, y=1, c=K.b), row(3, r * 0.4, lambda y, i: tor(r * 0.84, 0.8, 0, r * 0.65 + y, 0, K.l)), cyl(r * 0.9, r * 0.5, y=r * 1.2, c=K.c, r2=r * 0.1, seg=9), K.stilts(r, r, 3)]

    def dish(K, r):
        return [tor(r * 0.9, 1.2, c=K.b, pitch=24), row(4, r * 0.4, lambda x, i: box(0.8, 0.8, r * 1.7, x, 0, 0, K.l, pitch=24)), row(3, r * 0.5, lambda z, i: box(r * 1.7, 0.8, 0.8, 0, -z * 0.45, z, K.l)), lit(1.2, y=3, c=K.g)]

    def arm(K, l):
        return [can(1.2, l, c=K.b, rot=90, seg=6), row(4, l * 0.22, lambda x, i: tor(1.7, 0.6, x, 0, 0, K.l, roll=90, seg=8))]

    def rim(K, r):
        return around(16, r, lambda x, z, a: [cyl(0.9, 6 + int(a) % 5, x, 0, z, K.d if int(a) % 45 else K.l, seg=5)]) + [tor(r, 0.8, y=3, c=K.c)]

    def gun(K):
        return [cyl(5.4, 5, c=K.b, seg=8), cyl(7, 4, y=5, z=2, c=K.c, seg=9, r2=1), tube(1.5, 15, 0, 4, -10, K.d), both(box(1.2, 1, 9, 4, 3, -4, K.l)), lit(1, 0, 5, -6, K.g)]

    def cargo(K, s):
        return [sph(0, y=s * 0.24, c=K.l, rx=s * 0.4, ry=s * 0.34, rz=s * 0.4), tor(s * 0.3, 0.8, y=s * 0.46, c=K.b, seg=8)]

    def sheet(K, w, d):
        return [box(w, 0.8, d, c=K.l, s="plain"), row(4, d * 0.24, lambda z, i: box(w * 1.05, 0.9, 0.9, 0, 0.3, z, K.b))]

    def lamp(K, h):
        return [beam(0, 0, 0, 1, h + 2, 0, 1.2, K.b), beam(1, h + 1, 0, -3.4, h, 0, 0.8, K.b), sph(2.3, -3.6, h - 3, 0, K.g, 0.9, seg=8), cyl(2.6, 1.6, -3.6, h - 1.4, 0, K.c, seg=8, r2=0.4)]

    def wall(K, l):
        return [row(6, l / 6, lambda x, i: cyl(0.9, 7, x, 0, 0, K.d, seg=5)), box(l, 4, 1, y=1.4, c=K.c), box(l, 1, 1.6, y=5, c=K.l)]


def rv_watermill(K, R):
    return [K.stilts(26, 30, 6), box(30, 1.6, 34, y=4, c=K.b), at(K.thatch(20, 30, 9, 7), -5, 0), tor(12, 1.4, 17, 10, 0, K.d, roll=90), tor(12, 1.4, 22, 10, 0, K.d, roll=90), around(8, 1, lambda x, z, a: box(6.4, 1, 5, 19.5, 10 - z * 12, x * 12, K.b, pitch=a)), lit(1.4, -5, 8, -17, K.g)]


def rv_weir(K, R):   # woven walls that lead the fish into two baskets
    return [both(beam(4, 3, 12, 23, 3, -18, 1.6, K.c)), both(row(5, 1, lambda q, i: cyl(1, 9, 13.5 + q * 4.4, 0, -3 - q * 7, K.d, seg=5))), both(sph(0, 5, 3, 16, K.l, rx=4.4, ry=3.4, rz=7)), both(tor(4, 0.9, 5, 3, 11, K.b, pitch=90, seg=8)), box(7, 1.4, 13, 14, 5, 12, K.b), at(K.hut(5, 8), 15, 13), lit(1.2, 0, 6, 9, K.g)]


def rv_raft(K, R):
    return [row(6, 5, lambda x, i: can(2.6, 44 - (i * 5) % 7, x, 1.4, (i * 3) % 4 - 1.5, K.b if i % 2 else K.c, seg=8)), row(2, 24, lambda z, i: box(31, 1.4, 2, 0, 4, z, K.d)), at(K.thatch(16, 16, 7, 5), 0, 7), at(K.cargo(8), -8, -10), at(K.cargo(7), 7, -13), at(K.mast(24), 11, -2)]


def rv_reeds(K, R):   # sheaves set up to dry
    return [around(6, 15, lambda x, z, a: [cyl(5, 17, x, 0, z, K.l if int(a) % 120 else K.c, seg=8, r2=1.4), tor(3.4, 0.8, x, 9, z, K.a, seg=8), cyl(1.6, 4, x, 16, z, K.l, r2=3.4, seg=8)]), cyl(5, 20, c=K.c, seg=8, r2=1.6), tor(3.4, 0.8, y=10, c=K.a, seg=8)]


def rv_canoe(K, R):
    return [hul(24, 7, 5, 0, 1.6, 0, K.b, shape="tear"), hul(17, 4, 1, 0, 4.2, 1, "#2a2016", shape="tear"), row(2, 6, lambda z, i: box(5, 0.9, 1.2, 0, 4.4, z + 1, K.l)), beam(5, 1, -6, 7, 1.6, 9, 0.9, K.l)]


# ---------------------------------------------------------------------------------------------------- caves
@world
class Cv(Kit):
    """Cave people: hollowed stumps of dripstone with lit holes, rope bridges between them, baskets hung on beams."""
    c, d, l, a, b, g, w = "#7c6c60", "#40362f", "#a49484", "#b8803c", "#5f5a68", "#9fe0c0", "#ffb040"

    def stone(K, r, h, x=0, z=0, c=None, rot=0):
        return [cyl(r, h * 0.45, x, 0, z, c or K.c, r2=r * 0.72, seg=9, rot=rot), cyl(r * 0.76, h * 0.55, x, h * 0.42, z, K.l if not c else K.c, r2=r * 0.4, seg=9, rot=rot + 20)]

    def house(K, w, d, h=16):
        r = min(w, d) * 0.27
        A, B, C = (-w * 0.24, d * 0.18), (w * 0.24, d * 0.02), (-w * 0.06, -d * 0.28)
        return [K.stone(r, h * 1.2, *A), K.stone(r * 0.9, h, *B, K.b), K.stone(r * 0.72, h * 0.7, *C), beam(A[0], h * 0.8, A[1], B[0], h * 0.7, B[1], 2.6, K.a), beam(B[0], h * 0.5, B[1], C[0], h * 0.5, C[1], 2.4, K.a),
                cyl(r * 0.26, 1, A[0], h * 1.17, A[1], K.g, 0.7, seg=8), lit(1.6, C[0], h * 0.3, C[1] - r * 0.7, K.g), lit(1.6, B[0], h * 0.34, B[1] - r * 0.86, K.g), cyl(w * 0.45, 1.6, c=K.d, seg=9)]

    def hut(K, r, h=13):
        return [K.stone(r, h), lit(1.4, 0, h * 0.3, -r * 0.9, K.g), cyl(r * 0.24, 1, y=h * 0.95, c=K.d, seg=8), beam(0, h * 0.8, 0, r * 1.2, h * 0.7, r * 0.3, 1.2, K.a)]

    def base(K, r):
        return [sph(0, c=K.c, rx=r, ry=4, rz=r * 0.94, noise=0.12, s="rock"), cyl(r * 0.66, 1.6, y=2.4, c=K.d, seg=9)]

    def mast(K, h):
        return [K.stone(h * 0.16, h * 0.5), beam(0, h * 0.4, 0, 0, h, 0, 1.4, K.a), beam(-h * 0.2, h * 0.8, 0, h * 0.2, h * 0.86, 0, 1.2, K.a), both(sph(1.7, h * 0.19, h * 0.7, 0, K.g, 0.8, seg=8)), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r, r * 0.7, c=K.c, seg=9, r2=r * 0.86), cyl(r * 0.76, 0.8, y=r * 0.7, c="#3f7f78", e=0.2, seg=9), K.stone(r * 0.3, r * 1.3, r * 0.7, r * 0.6)]

    def dish(K, r):
        return [cyl(r, 1.8, c=K.l, seg=9, pitch=22), tor(r * 0.6, 0.9, y=1.4, c=K.a, pitch=22, seg=9), cyl(r * 0.2, 1.4, y=1, c=K.g, e=0.6, pitch=22, seg=8)]

    def arm(K, l):
        return [box(l, 1.8, 1.8, y=-1, c=K.a), row(3, l * 0.3, lambda x, i: [sph(0, x, -4, 0, K.l, rx=2.4, ry=2, rz=2.4, seg=8), box(3.4, 0.8, 0.8, x, 1, 0, K.d)])]

    def rim(K, r):
        return around(9, r, lambda x, z, a: con(r * 0.16, 6 + int(a) % 7, x, 3, z, K.c if int(a) % 120 else K.l, pitch=90, r2=0.6))

    def gun(K):
        return [cyl(6.4, 5, c=K.c, seg=9, r2=5), box(3, 3, 9, y=5, z=2, c=K.a), tube(2, 14, 0, 4.4, -9, K.d), tor(2.8, 1, 0, 4.4, -13, K.a, pitch=90, seg=8), lit(1.1, 0, 9, 3, K.g)]

    def cargo(K, s):
        return [cyl(s * 0.34, s * 0.44, c=K.a, r2=s * 0.42, seg=8), sph(0, y=s * 0.44, c=K.l, rx=s * 0.34, ry=s * 0.16, rz=s * 0.34, seg=8)]

    def sheet(K, w, d):
        return [plt([(-w / 2, -d * 0.4), (w * 0.4, -d / 2), (w / 2, d * 0.44), (-w * 0.42, d / 2)], 1.2, c=K.b), box(w * 0.1, 1.4, d, c=K.a)]

    def lamp(K, h):
        return [K.stone(3.4, h * 0.6), cry(1.8, 8, y=h * 0.86, c=K.g, e=0.7, seg=6, pitch=90)]

    def wall(K, l):
        return [row(5, l / 5, lambda x, i: con(l * 0.11, 9 - i % 2 * 3, x, 3, i % 2 * 2 - 1, K.c if i % 2 else K.b, pitch=90, r2=1))]


def cv_ropebridge(K, R):
    return [both(K.stone(10, 18, 18, 0)), row(9, 3.4, lambda x, i: box(2.6, 1, 8, x, 13 - (16 - abs(i - 4) ** 2) * 0.24, 0, K.a if i % 2 else K.l)), row(2, 9, lambda z, i: beam(-12, 16, z, 12, 16, z, 0.7, K.d)), both(lit(1.5, 18, 18.6, 0, K.g)), box(16, 0.8, 50, c="#1a1614", rot=10)]


def cv_basketcrane(K, R):
    return [K.stone(14, 20, 4, 8), beam(4, 18, 8, -8, 27, -20, 2.4, K.a), beam(4, 30, 10, 4, 15, 8, 2, K.a), beam(4, 30, 10, -8, 28, -19, 0.7, K.l), cyl(5, 6, -8, 7, -19, K.a, seg=9, r2=6.4), sph(0, -8, 13, -19, K.b, rx=5, ry=2, rz=5), cyl(0.6, 14, -8, 13, -19, K.d, seg=5), lit(1.5, 4, 8, -4, K.g)]


def cv_bellstone(K, R):   # stones that ring, each with its hammer
    return [around(3, 13, lambda x, z, a: [box(5, 22 - int(a) // 40, 9, x, 0, z, K.l if a else K.b, t=0.3, rot=a + 30), tor(3, 1, x * 1.5, 12, z * 1.5, K.a, pitch=90, rot=a, seg=8)]), sph(5, y=4, c=K.g, e=0.35), cyl(20, 1.6, c=K.d, seg=9)]


def cv_dripwell(K, R):
    return [cyl(16, 5, c=K.c, seg=9, r2=14), cyl(11, 0.8, y=5, c="#2f8a80", e=0.3, seg=9), row(3, 1, lambda q, i: tor(4 + i * 3, 0.5, 0, 5.8, 0, K.g, 0.4)), around(3, 17, lambda x, z, a: beam(x, 2, z, x * 0.1, 28, z * 0.1, 2, K.a)), con(3.4, 13, y=22, c=K.l, pitch=-90, r2=0.4)]


# ---------------------------------------------------------------------------------------------------- docks and hangars
@world
class Dk(Kit):
    """Docks: portal frames over open bays, jaws, rails, striped edges; one sees the ships' places, not roofs."""
    c, d, l, a, b, g, w = "#56606a", "#2b3138", "#8f9aa4", "#d09a30", "#3f5a70", "#70d0ff", "#ff6030"

    def portal(K, w, h, z=0, c=None):
        return [both(box(3, h, 4, w / 2, 0, z, K.l)), box(w + 5, 3, 4.4, 0, h, z, c or K.c), both(beam(w / 2, h * 0.6, z, w * 0.3, h + 1, z, 1.6, K.d))]

    def stripes(K, w, x=0, y=0, z=0):
        return row(max(3, int(w / 7)), 7, lambda q, i: box(3.4, 0.7, 3, x + q, y, z, K.a, rot=30))

    def house(K, w, d, h=15):
        n = max(2, int(d / 15))
        return [box(w * 0.96, 1.6, d * 0.98, c=K.d), row(n, d * 0.86 / n, lambda z, i: K.portal(w * 0.84, h, z, K.c if i % 2 else K.b)), box(w * 0.22, h * 0.8, d * 0.8, -w * 0.3, 0, 0, K.c), hul(d * 0.7, w * 0.36, h * 0.5, w * 0.12, h * 0.32, 0, K.l, shape="hex"),
                K.stripes(w * 0.8, 0, 1.6, -d * 0.45), lit(1.3, w * 0.42, h + 3.4, -d * 0.3, K.g), lit(1.3, -w * 0.42, h + 3.4, -d * 0.3, K.g)]

    def hut(K, r, h=12):
        return [box(r * 1.5, h * 0.7, r * 1.2, c=K.c), box(r * 1.9, 1.4, r * 1.7, y=h * 0.7, c=K.b), box(r * 1.5, h * 0.2, 0.9, y=h * 0.46, z=-r * 0.62, c=K.g, e=0.6), box(r * 0.5, h * 0.3, r * 0.5, r * 0.4, h * 0.8, r * 0.3, K.l)]

    def base(K, r):
        return [box(r * 1.8, 2.6, r * 1.3, c=K.d), row(2, r * 1.5, lambda z, i: box(r * 1.8, 3, 2.4, 0, 0, z, K.l)), row(2, r * 1.5, lambda z, i: row(3, r * 0.5, lambda x, j: box(r * 0.2, 0.6, 2.6, x, 3, z, K.a)))]

    def mast(K, h):
        return [both(box(1.4, h, 1.4, 2.4, 0, 0, K.l)), row(4, h * 0.22, lambda y, i: box(6, 0.9, 1, 0, h * 0.5 + y, 0, K.d, roll=30 if i % 2 else -30)), box(h * 0.4, 2, 2, h * 0.1, h, 0, K.a), K.top(h + 3)]

    def tank(K, r):
        return [both(can(r * 0.44, r * 1.9, r * 0.48, r * 0.6, 0, K.c, seg=12)), row(2, r * 1.2, lambda z, i: box(r * 2, r * 0.5, 2, 0, 0, z, K.a)), box(1.6, 1.4, r * 1.7, y=r * 0.8, c=K.d)]

    def dish(K, r):
        return [box(r * 1.7, 1.4, r * 1.2, c=K.b, pitch=22), box(r * 1.5, 0.8, r * 0.2, y=1, c=K.l, pitch=22), box(r * 0.2, 1, r, y=1, c=K.l, pitch=22), lit(1.1, 0, 4, -r * 0.3, K.w)]

    def arm(K, l):
        return [box(l, 2, 1.4, y=-1, z=-1.6, c=K.l), box(l, 2, 1.4, y=-1, z=1.6, c=K.l), box(l * 0.16, 3, 6, l * 0.22, -1, 0, K.a)]

    def rim(K, r):
        return [around(4, r, lambda x, z, a: [box(r * 1.1, 2.4, 3, x, 0, z, K.l, rot=a), at(K.stripes(r), x, z, 2.4, rot=a)])]

    def gun(K):
        return [box(12, 4, 8, c=K.d), both(box(3, 7, 9, 5, 0, 0, K.c)), tube(1.3, 16, 2, 5, -9, K.l, m=1), box(6, 1, 2, y=7, z=2, c=K.a), lit(1, 0, 6, 3, K.w)]

    def cargo(K, s):
        return [box(s * 0.5, s * 0.46, s * 1.05, c=K.b), row(3, s * 0.34, lambda z, i: box(s * 0.54, s * 0.48, s * 0.06, 0, 0, z, K.a))]

    def sheet(K, w, d):
        return [box(w, 0.9, d, c=K.c), both(box(w * 0.08, 1.4, d, w * 0.46, 0, 0, K.a))]

    def lamp(K, h):
        return [box(3, 1.6, 3, c=K.d), box(1.2, h, 1.2, c=K.l), box(7, 1.6, 3, y=h, z=-1.6, c=K.d), row(3, 2.2, lambda x, i: lit(1, x, h + 1.8, -2, K.g))]

    def wall(K, l):
        return [box(l, 2, 3, c=K.d), both(box(1.6, 5, 3, l * 0.46, 0, 0, K.l)), box(l, 1.4, 1.4, y=4, c=K.a)]


def dk_jaws(K, R):   # clamps that hold a hull by its flanks
    return [box(46, 2, 50, c=K.d), both(row(2, 26, lambda z, i: [box(10, 13, 9, 21, 1, z, K.c), beam(20, 13, z, 9, 9, z, 4, K.a), box(3, 6, 10, 8.4, 5, z, K.l)])), hul(46, 14, 10, 0, 8, 0, K.b, shape="hex"), box(4, 1, 20, y=13, z=4, c=K.l), both(lit(1.4, 21, 15, -13, K.g)), row(2, 50, lambda z, i: K.stripes(40, 0, 2, z * 0.94))]


def dk_slip(K, R):
    return [both(box(8, 7, 56, 21, 0, 0, K.c)), row(9, 6, lambda z, i: box(32, 1, 2, 0, 0.6, z, K.l)), both(row(4, 14, lambda z, i: beam(17, 7, z, 9, 2.4, z, 1.6, K.a))), box(56, 3, 5, y=16, z=12, c=K.b), both(box(3, 16, 5, 25, 0, 12, K.l)), box(9, 5, 9, 8, 18, 12, K.d), row(5, 11, lambda z, i: both(lit(1, 17, 8, z, K.g)))]


def dk_turntable(K, R):
    return [cyl(22, 2, c=K.d), tor(21, 1.4, y=2, c=K.a), spinning([box(13, 1.6, 40, y=2, c=K.c), both(box(1.4, 1.2, 40, 4, 3.4, 0, K.l)), box(16, 5, 6, 0, 2, 14, K.b)], 9), around(4, 23, lambda x, z, a: lit(1.3, x, 4, z, K.g), 45)]


def dk_doors(K, R):   # a hatch in the deck, half open
    return [box(48, 3, 44, c=K.c), box(36, 0.8, 32, y=3, c="#10151a"), both(box(14, 2, 34, 17, 4, 0, K.l)), both(row(4, 8, lambda z, i: box(10, 0.7, 2, 17, 6, z, K.d))), row(4, 6, lambda z, i: lit(1.1, 0, 4, z * 1.2, K.g)), row(2, 41, lambda z, i: K.stripes(44, 0, 3, z)), both(box(6, 9, 6, 22, 0, 19, K.b))]


def dk_bollard(K, R):
    return [box(11, 1.6, 11, c=K.d), cyl(3.4, 7, y=1, c=K.a, seg=8), cyl(4.6, 1.6, y=8, c=K.l, seg=8), tor(5.4, 1.2, y=2.4, c=K.b, seg=8)]


# ---------------------------------------------------------------------------------------------------- mines
@world
class Mi(Kit):
    """Mines: lean-tos of corrugated iron against tarred timber frames, winding wheels, chutes, spoil."""
    c, d, l, a, b, g, w = "#7a6a58", "#352c26", "#98897a", "#a8482c", "#54504e", "#ffc860", "#ff5030"

    def lean(K, w, d, h, x=0, z=0, rot=0, c=None):
        """A shed whose one roof falls to +x."""
        return at([box(w * 0.9, h * 0.6, d * 0.94, c=K.d), box(w * 1.06, 1.2, d, y=h * 0.76, c=c or K.c, roll=-math.degrees(math.atan2(h * 0.4, w))), row(3, d * 0.3, lambda q, i: box(w * 1.04, 1.3, 1, 0, h * 0.8 + 0.2, q, K.l, roll=-math.degrees(math.atan2(h * 0.4, w))))], x, z, rot=rot)

    def frame(K, r, h):
        return [both(beam(r, 0, r, r * 0.3, h, 0, 1.8, K.b)), both(beam(r, 0, -r * 0.7, r * 0.3, h, 0, 1.8, K.b)), box(r * 1.2, 1.4, 1.4, y=h * 0.5, z=r * 0.4, c=K.b)]

    def wheel(K, r, x=0, y=0, z=0):
        return [tor(r, 1.1, x, y, z, K.a, roll=90), box(0.9, r * 2, 0.9, x, y - r, z, K.l), box(0.9, 0.9, r * 2, x, y - 0.4, z, K.l)]

    def house(K, w, d, h=14):
        return [K.lean(w * 0.5, d * 0.92, h, -w * 0.24, 0, 180), K.lean(w * 0.46, d * 0.6, h * 0.8, w * 0.24, d * 0.14, 0, K.a), K.lean(w * 0.4, d * 0.3, h * 0.55, w * 0.22, -d * 0.32, 90, K.b), box(4, h + 9, 4, -w * 0.08, 0, d * 0.34, K.b), lit(1.4, w * 0.04, h * 0.5, -d * 0.44, K.g)]

    def hut(K, r, h=12):
        return [K.lean(r * 1.7, r * 1.7, h * 1.1), lit(1.2, 0, h * 0.4, -r * 0.95, K.g), cyl(r * 0.16, h * 0.8, -r * 0.5, h * 0.6, r * 0.4, K.b, seg=6)]

    def base(K, r):
        return [row(4, r * 0.46, lambda z, i: box(r * 1.8, 2, r * 0.3, 0, 0, z, K.b)), both(box(r * 0.24, 3, r * 1.8, r * 0.6, 0, 0, K.c))]

    def mast(K, h):
        return [K.frame(h * 0.2, h), box(2, h * 0.3, 2, y=h * 0.8, c=K.b), box(h * 0.36, 1.2, 2, y=h * 0.86, c=K.a), K.top(h * 1.1 + 1)]

    def tank(K, r):
        return [cyl(r * 0.86, r * 1.3, y=1.5, c=K.a, seg=9), tor(r * 0.88, 0.8, y=r * 0.9, c=K.d, seg=9), box(r * 0.9, 1, r * 1.6, y=r * 1.3 + 1.6, c=K.l, rot=20), K.frame(r * 0.9, r)[:4]]

    def dish(K, r):
        return [plt([(-r, -r * 0.5), (r, -r * 0.5), (r * 0.6, r * 0.6), (-r * 0.6, r * 0.6)], 1.4, c=K.c, pitch=24), row(3, r * 0.5, lambda x, i: box(0.9, 1.4, r, x, 0.4, 0, K.l, pitch=24)), lit(1.2, 0, 4, -r * 0.2, K.w)]

    def arm(K, l):
        return [box(l, 1.4, 1.2, y=-2, z=-1.6, c=K.b), box(l, 1.4, 1.2, y=-2, z=1.6, c=K.b), box(l, 1, 1.2, y=1.4, c=K.b), row(5, l * 0.2, lambda x, i: box(1, 1, 4, x, -1, 0, K.a, rot=40 if i % 2 else -40))]

    def rim(K, r):
        return around(7, r, lambda x, z, a: sph(0, x, 0, z, K.c if int(a) % 103 else K.b, rx=r * 0.4, ry=4, rz=r * 0.22, rot=a, noise=0.24, s="rock"))

    def gun(K):
        return [box(10, 4, 11, c=K.b), box(11, 1.2, 9, y=6, z=2, c=K.c, pitch=16), tube(1.8, 15, 0, 4, -10, K.d), both(can(3, 1.6, 6, 2.4, 2, K.a, rot=90, seg=9)), lit(1, 4, 7.4, 3, K.g)]

    def cargo(K, s):
        return [box(s * 0.7, s * 0.4, s * 0.9, y=s * 0.12, c=K.a, t=-0.2), sph(0, y=s * 0.5, c=K.b, rx=s * 0.3, ry=s * 0.2, rz=s * 0.4, noise=0.25, s="rock", seg=8)]

    def sheet(K, w, d):
        return [box(w, 1, d, c=K.c), row(5, w * 0.2, lambda x, i: box(0.8, 1.5, d, x, 0, 0, K.l))]

    def lamp(K, h):
        return [beam(-2, 0, 0, 0, h, 0, 1.4, K.b), beam(0, h, 0, 4, h - 1, 0, 1, K.b), cyl(3, 1.6, 4, h - 2, 0, K.a, r2=0.8, seg=8), lit(1.5, 4, h - 0.2, 0, K.g)]

    def wall(K, l):
        return [row(4, l / 4, lambda x, i: box(l * 0.26, 6, 1.4, x, 0, i % 2 * 0.8, K.c if i % 2 else K.a, rot=4 if i % 2 else -3)), box(l, 1.4, 1.4, y=3, z=1.6, c=K.b)]


def mi_headframe(K, R):
    return [both(beam(13, 0, 22, 5, 34, -4, 2.6, K.b)), both(beam(9, 0, -20, 5, 34, -6, 2.6, K.b)), box(14, 2, 12, y=33, z=-5, c=K.c), both(K.wheel(8, 3.4, 40, -5)), K.lean(24, 18, 13, 0, 21, 90), beam(-3.4, 47, -6, -3, 12, 19, 0.6, K.l), beam(3.4, 47, -6, 3, 12, 19, 0.6, K.l), box(13, 7, 13, z=-6, c=K.d), lit(1.4, 0, 36, -12, K.g), at(K.cargo(9), 20, -14)]


def mi_spoiltip(K, R):
    return [con(23, 17, 2, 8, 2, "#5a4f48", pitch=90, r2=2, noise=0.12), con(12, 9, -13, 4, -12, "#6a5c50", pitch=90, r2=1.4, noise=0.12), beam(24, 0, 16, 3, 19, 2, 2.4, K.b), beam(24, 1.6, 16, 3, 20.6, 2, 1.2, K.a), at(K.cargo(7), 12, 8, 9, rot=-54)]


def mi_ladders(K, R):   # a square pit with galleries round its walls
    return [around(4, 20, lambda x, z, a: box(46, 5, 7, x, 0, z, K.c if int(a) % 180 else K.a, rot=a)), around(4, 13, lambda x, z, a: box(29, 2.6, 5, x, 0, z, K.b, rot=a)), box(21, 0.8, 21, c="#120e0c"), beam(-9, 0.5, -3, -20, 5.4, 6, 2, K.l), beam(6, 0.5, 9, 14, 5.4, 20, 2, K.l), at(K.frame(8, 20), 6, -8), lit(1.4, -14, 4, -14, K.g), lit(1.4, 14, 4, 14, K.g)]


def mi_crusher(K, R):
    return [box(34, 13, 26, z=8, c=K.d), both(can(7, 24, 7.4, 13, 8, K.b, seg=10)), box(36, 1.4, 6, y=16, z=20, c=K.a, pitch=24), beam(0, 18, 8, 0, 3, -26, 5, K.l), beam(0, 20.4, 8, 0, 5.4, -26, 2.4, K.d), sph(0, 0, 1, -24, "#6a5c50", rx=10, ry=4, rz=6, noise=0.24, s="rock"), lit(1.4, 16, 14, -4, K.g)]


def mi_props(K, R):
    return [row(4, 4, lambda x, i: can(1.7, 21 - i % 2 * 3, x, 1.8, 0, K.c if i % 2 else K.l, seg=7)), row(3, 4, lambda x, i: can(1.7, 19, x, 4.6, 0.6, K.l if i % 2 else K.b, seg=7)), box(17, 1, 1.4, y=5.8, c=K.a)]


# ---------------------------------------------------------------------------------------------------- the cold archive
@world
class Kd(Kit):
    """The cold archive: thin black steles in rows, frost on their edges, sleepers' lids of pale glass between them."""
    c, d, l, a, b, g, w = "#3c4a5c", "#1e2632", "#8fa6b8", "#6a5a9a", "#56687c", "#a8e0ff", "#ff5060"

    def stele(K, h, x=0, z=0, l=12, c=None, rot=0):
        return [box(3, h, l, x, 0, z, c or K.c, rot=rot), box(1, 1, l * 0.94, x, h, z, K.l, rot=rot)]

    def lid(K, x=0, z=0, y=0, s=1.0, rot=0, on=True):
        return at([hul(13 * s, 6 * s, 3.4 * s, 0, 1.4 * s, 0, K.b, shape="cigar"), sph(0, 0, 2.4 * s, -1.6 * s, K.g, 0.35 if on else 0.05, rx=1.8 * s, ry=1.3 * s, rz=3.4 * s, seg=8)], x, z, y, rot=rot)

    def house(K, w, d, h=17):
        n = max(3, int(w / 11))
        return [box(w * 0.98, 2.4, d * 0.98, c=K.d), row(n, w * 0.9 / n, lambda x, i: [K.stele(h - abs(i - (n - 1) / 2) * 2, x, d * 0.2, d * 0.5), K.lid(x, -d * 0.27, 2.4, 0.9, 0, i % 3 != 1)]), box(w * 0.94, 1, 1.4, y=2.6, z=-d * 0.08, c=K.a)]

    def hut(K, r, h=13):
        return [box(r * 1.7, 2, r * 1.7, c=K.d), both(K.stele(h, r * 0.5, 0, r * 1.5)), box(r * 0.7, h * 0.6, r * 1.1, c=K.b), box(r * 0.5, 1, 1.4, y=h * 0.6, z=-r * 0.3, c=K.g, e=0.7)]

    def base(K, r):
        return [cyl(r * 1.1, 1.6, c=K.d, seg=4, rot=45), box(r * 1.2, 1.6, r * 1.2, y=1.5, c=K.b), box(r * 1.5, 0.6, 1, y=1.6, c=K.l, rot=45), box(r * 1.5, 0.6, 1, y=1.6, c=K.l, rot=-45)]

    def mast(K, h):
        return [K.stele(h, 0, 0, 5), box(1, h * 0.7, 9, c=K.b), row(3, h * 0.2, lambda y, i: box(5, 0.8, 0.8, 0, h * 0.6 + y, -2.6, K.g, 0.7)), K.top(h + 2)]

    def tank(K, r):
        return [hul(r * 2, r * 1.3, r * 0.9, 0, r * 0.4, 0, K.b, shape="cigar"), row(3, r * 0.5, lambda z, i: box(r * 1.5, r * 0.96 - abs(i - 1) * r * 0.2, 1, 0, 0, z, K.l)), sph(0, 0, r * 0.8, -r * 0.2, K.g, 0.3, rx=r * 0.2, ry=1, rz=r * 0.4)]

    def dish(K, r):
        return [plt([(0, -r), (r * 0.8, 0), (0, r), (-r * 0.8, 0)], 1.4, c=K.c, pitch=24), plt([(0, -r * 0.6), (r * 0.46, 0), (0, r * 0.6), (-r * 0.46, 0)], 1, y=1.2, c=K.l, pitch=24), lit(1.2, 0, 4, 0, K.w)]

    def arm(K, l):
        return [box(l, 1.2, 4, c=K.c), box(l * 0.96, 0.8, 0.9, y=1.2, z=-1.4, c=K.l), row(3, l * 0.3, lambda x, i: box(1.4, 3, 5, x, -1, 0, K.d))]

    def rim(K, r):
        return around(12, r, lambda x, z, a: [box(1.8, 5 + (int(a) % 90 == 0) * 6, 5, x, 0, z, K.c if int(a) % 90 else K.b, rot=a)]) + [tor(r, 0.7, y=1, c=K.l)]

    def gun(K):
        return [both(K.stele(8, 4.4, 1, 12)), box(6, 5, 7, z=2, c=K.d), tube(1.4, 17, 0, 4.4, -9, K.b), tor(2.4, 0.8, 0, 4.4, -13, K.g, 0.5, pitch=90, seg=8), lit(1, 0, 6.4, 3, K.w)]

    def cargo(K, s):
        return [K.lid(0, 0, 0, s / 13.0)]

    def sheet(K, w, d):
        return [box(w, 0.8, d, c=K.c), box(w * 0.92, 0.5, d * 0.1, y=0.7, z=-d * 0.3, c=K.l), box(w * 0.92, 0.5, d * 0.1, y=0.7, z=d * 0.1, c=K.l)]

    def lamp(K, h):
        return [box(5, 1.4, 5, c=K.d), box(1.2, h, 3.4, c=K.b), box(1.8, h * 0.5, 1, y=h * 0.5, z=-2, c=K.g, e=0.9)]

    def wall(K, l):
        return [row(6, l / 6, lambda x, i: box(l * 0.13, 5 + i % 2 * 2, 1.8, x, 0, 0, K.c if i % 2 else K.b)), box(l, 0.8, 2.4, y=2, c=K.l)]


def kd_sleepers(K, R):   # a rosette of lids round a cold spring
    return [cyl(24, 2, c=K.d), around(8, 16, lambda x, z, a: K.lid(x, z, 2, 1.0, a, int(a) % 135)), cyl(6, 12, c=K.c, seg=8), cyl(4.4, 0.8, y=12, c=K.g, e=0.6, seg=8), tor(24, 1, y=2, c=K.l)]


def kd_drawers(K, R):   # a wall of drawers, some pulled out
    return [box(18, 22, 54, 10, 0, 0, K.c), row(6, 8.6, lambda z, i: [box(6 + (i * 5 % 4) * 5, 5, 7, -1 - (i * 5 % 4) * 2.4, 6 + i % 2 * 6, z, K.b if i % 2 else K.a), lit(0.9, -4 - (i * 5 % 4) * 5, 12 + i % 2 * 6, z, K.g)]), box(19, 1, 1.4, 10, 22, 0, K.l), box(1.4, 1, 54, 4, 22, 0, K.l), box(26, 1.6, 54, -14, 0, 0, K.d)]


def kd_index(K, R):   # a wheel of steles: the catalogue
    return [K.base(15), spinning([around(10, 14, lambda x, z, a: box(1.6, 14 + int(a) % 4 * 2, 13, x, 4, z, [K.c, K.b, K.a][int(a / 36) % 3], rot=a)), cyl(4, 16, y=3, c=K.l, seg=8), lit(1.8, 0, 20, 0, K.g)], 12)]


def kd_vaultdoor(K, R):
    return [box(54, 6, 40, z=5, c=K.d), can(19, 6, 0, 8, -10, K.c, pitch=60, seg=20), can(12, 1.4, 0, 9.6, -13.2, K.l, pitch=60, seg=16), around(8, 1, lambda x, z, a: beam(0, 10.6, -13.6, x * 16, 10.4 - z * 6, -13.4 + z * 12, 1.2, K.a)), both(K.stele(20, 23, 10, 26)), lit(1.6, 0, 12, -14, K.w)]


def kd_lidlet(K, R):
    return [box(10, 1.4, 17, c=K.d), K.lid(0, 0, 1.4, 1.1), both(box(1, 5, 14, 5, 0, 0, K.c))]


# ---------------------------------------------------------------------------------------------------- the Directorate
@world
class Dt(Kit):
    """The Directorate's own quarters: stepped blocks that stand to attention, all of them symmetrical, a red spine on top."""
    c, d, l, a, b, g, w = "#5a5e66", "#2c2f36", "#868c96", "#a82c30", "#43474f", "#ffd8a0", "#ff3030"

    def block(K, w, d, h, x=0, z=0):
        return [box(w, h * 0.5, d, x, 0, z, K.b, t=0.06), box(w * 0.78, h * 0.3, d * 0.84, x, h * 0.5, z, K.c, t=0.06), box(w * 0.5, h * 0.2, d * 0.68, x, h * 0.8, z, K.l), box(w * 0.14, 1, d * 0.7, x, h, z, K.a)]

    def house(K, w, d, h=17):
        return [both(K.block(w * 0.28, d * 0.86, h * 0.7, w * 0.34, d * 0.04)), K.block(w * 0.44, d * 0.98, h), both(row(4, d * 0.18, lambda z, i: box(1, 1, d * 0.07, w * 0.225, h * 0.52, z, K.g, 0.7))), both(box(3, h * 0.9, 3, w * 0.16, 0, -d * 0.46, K.l))]

    def hut(K, r, h=13):
        return [K.block(r * 1.5, r * 1.7, h), both(box(r * 0.3, h * 0.7, r * 0.3, r * 0.76, 0, -r * 0.7, K.l)), box(r * 0.8, 1, 0.8, y=h * 0.5, z=-r * 0.84, c=K.g, e=0.7)]

    def base(K, r):
        return [box(r * 1.9, 1.8, r * 1.9, c=K.d), box(r * 1.5, 1.4, r * 1.5, y=1.7, c=K.b), around(4, r * 0.9, lambda x, z, a: box(r * 0.24, 4.4, r * 0.24, x * 1.25, 0, z * 1.25, K.a), 45)]

    def mast(K, h):
        return [box(6, h * 0.3, 6, c=K.b, t=0.3), box(2.4, h, 2.4, c=K.l), both(box(1, h * 0.5, 5, 2.4, h * 0.4, 0, K.a)), box(8, 1.6, 8, y=h * 0.94, c=K.c), K.top(h + 3)]

    def tank(K, r):
        return [cyl(r * 0.9, r, c=K.c, seg=8), box(r * 0.5, r * 1.12, r * 2, c=K.b), box(r * 2, r * 1.12, r * 0.5, c=K.b), cyl(r * 0.4, 1.4, y=r * 1.1, c=K.a, seg=8)]

    def dish(K, r):
        return [box(r * 1.8, 1.6, r * 1.1, c=K.b, pitch=24), row(5, r * 0.32, lambda x, i: box(r * 0.2, 0.8, r, x, 1.2, 0, K.l, pitch=24)), both(box(1.6, 5, r * 1.2, r * 0.92, -2, 0, K.a)), lit(1.2, 0, 4, 0, K.w)]

    def arm(K, l):
        return [box(l, 3, 3, y=-1.4, c=K.c, t=0.1), both(box(l * 0.1, 4.4, 5, l * 0.42, -2, 0, K.a)), box(l * 0.7, 0.8, 1, y=1.6, c=K.l)]

    def rim(K, r):
        return around(4, r * 0.94, lambda x, z, a: [box(r * 1.2, 4, 4, x, 0, z, K.c, rot=a, t=0.1), box(r * 0.3, 5.4, 5, x, 0, z, K.a, rot=a)])

    def gun(K):
        return [box(11, 5, 11, c=K.b, t=0.12), box(7, 3, 9, y=5, z=1, c=K.c), tube(1.7, 18, 2.4, 4, -11, K.d, m=1), box(1.6, 1, 9, y=8, z=1, c=K.a), lit(1, 0, 6, -5, K.w)]

    def cargo(K, s):
        return [box(s * 0.7, s * 0.5, s * 0.7, c=K.b), box(s * 0.76, s * 0.12, s * 0.76, y=s * 0.5, c=K.l), box(s * 0.2, 0.7, s * 0.5, y=s * 0.62, c=K.a)]

    def sheet(K, w, d):
        return [box(w, 1, d, c=K.b), box(w * 0.2, 0.6, d * 0.96, y=1, c=K.a), both(box(w * 0.05, 1.6, d, w * 0.48, 0, 0, K.l))]

    def lamp(K, h):
        return [box(4.4, 3, 4.4, c=K.b), box(1.6, h, 1.6, c=K.l), box(5, 2.4, 5, y=h, c=K.d), box(3.4, 0.8, 3.4, y=h + 2.4, c=K.g, e=1)]

    def wall(K, l):
        return [box(l, 5, 4, c=K.c, t=0.12), row(3, l * 0.4, lambda x, i: box(l * 0.09, 7, 5, x, 0, 0, K.a if i == 1 else K.l))]


def dt_ziggurat(K, R):
    return [row(5, 1, lambda q, i: box(56 - i * 10, 5, 52 - i * 10, 0, i * 5, 0, [K.d, K.b, K.c, K.b, K.l][i])), box(8, 24, 12, z=-19, c=K.a, t=0.4), box(5, 1, 30, y=25, c=K.a), both(row(3, 11, lambda z, i: lit(1.2, 23.4, 5.6, z, K.g))), both(box(4, 14, 4, 21, 5, -20, K.l))]


def dt_eagle(K, R):   # a monument with two wings
    return [box(30, 3, 22, c=K.d), box(9, 30, 9, y=3, c=K.b, t=0.2), both(row(4, 1, lambda q, i: box(21 - i * 3.4, 1.8, 4.4, 14 - i * 1.7, 27 - i * 3.4, -3 + i * 5, K.l if i % 2 else K.c, roll=14, rot=14))), box(5, 9, 5, y=31, c=K.a), lit(1.6, 0, 41, 0, K.w), both(lit(1.3, 12, 4, -9, K.g))]


def dt_parade(K, R):
    return [box(50, 1.4, 50, c=K.d), row(5, 9, lambda x, i: row(3, 11, lambda z, j: box(5, 3 if (i + j) % 2 else 2.4, 7, x, 1.2, z + 4, K.b if j % 2 else K.c))), box(46, 1, 2.4, y=1.4, z=-14, c=K.a), box(18, 9, 9, z=-20, c=K.l, t=0.1), box(6, 1, 9, y=9, z=-20, c=K.a), both(at(K.mast(26), 20, -20))]


def dt_eye(K, R):   # the watch: a slit that turns
    return [K.base(21), box(13, 18, 13, y=3, c=K.b, t=0.2), at([box(20, 7, 14, y=21, c=K.c, t=0.12), box(16, 2, 1.4, y=24, z=-7, c=K.w, e=0.8), box(3, 1, 13, y=28, c=K.a), both(box(3, 9, 6, 10, 20, 2, K.l))], group="spin", spin=16)]


# ---------------------------------------------------------------------------------------------------- the gardeners of Pyra
@world
class Gd(Kit):
    """Gardeners of glass: trays of crystal under awnings of mirrors, thin brass stems, nothing solid but the pots."""
    c, d, l, a, b, g, w = "#8f7f62", "#4f4230", "#c0ac84", "#5a8f86", "#9a5f3c", "#a0ffe0", "#ff7050"

    def bed(K, w, d, x=0, z=0, y=0, n=4, c=None):
        """A tray with crystals in a row."""
        long = max(w, d) * 0.86
        return at([box(w, 3, d, c=K.b), box(w * 0.86, 0.6, d * 0.86, y=3, c=K.d), row(n, long / n, lambda q, i: cry(min(w, d) * 0.17, 7 + i * 5 % 4 * 1.6, q if w > d else 0, 6, 0 if w > d else q, c or K.a, 0.12, seg=5, pitch=74, rot=i * 77))], x, z, y)

    def mirror(K, r, x=0, z=0, y=8, lean=26, rot=0):
        return at([cyl(0.8, y, c=K.d, seg=5), plt(ngon(5, r), 1, y=y, c=K.l, pitch=lean), plt(ngon(5, r * 0.7), 0.8, y=y + 0.9, c="#88a8b8", pitch=lean, e=0.06)], x, z, rot=rot)

    def house(K, w, d, h=13):
        return [box(w * 0.94, 1.4, d * 0.94, c=K.c), both(K.bed(w * 0.22, d * 0.74, w * 0.32, d * 0.04, 1, 5)), cyl(w * 0.17, h * 0.7, y=1, z=d * 0.12, c=K.b, seg=5), cyl(w * 0.22, h * 0.36, y=h * 0.7, z=d * 0.12, c=K.l, seg=5, r2=w * 0.05), K.mirror(w * 0.13, -w * 0.08, -d * 0.3, h * 0.8), K.mirror(w * 0.13, w * 0.12, -d * 0.3, h * 0.6, 26, 30), lit(1.4, 0, h + 1.6, d * 0.12, K.g)]

    def hut(K, r, h=12):
        return [cyl(r * 0.76, h * 0.6, c=K.b, seg=5), cyl(r * 1.08, h * 0.4, y=h * 0.6, c=K.l, seg=5, r2=r * 0.2), cry(1.6, 6, y=h + 2, c=K.g, e=0.5, seg=5, pitch=90)]

    def base(K, r):
        return [cyl(r, 2.4, c=K.c, seg=5), tor(r * 0.8, 1, y=2.6, c=K.b, seg=5), cyl(r * 0.3, 1, y=2.2, c=K.d, seg=5)]

    def mast(K, h):
        return [cyl(1, h, c=K.d, seg=5), around(3, 1, lambda x, z, a: at(plt([(-1.6, 0), (0, -h * 0.2), (1.6, 0)], 0.8, y=h * (0.5 + a / 900), c=K.a if a else K.l), 0, 0, rot=a)), cry(1.8, 7, y=h, c=K.g, e=0.5, seg=5, pitch=90), cyl(4, 2, c=K.b, seg=5)]

    def tank(K, r):
        return [cyl(r * 0.6, r * 0.5, c=K.b, seg=5, r2=r * 0.9), sph(0, y=r * 0.8, c="#5a8a88", rx=r * 0.74, ry=r * 0.6, rz=r * 0.74, e=0.1), around(5, r * 0.8, lambda x, z, a: beam(x, 1, z, x * 0.7, r * 1.3, z * 0.7, 0.9, K.d))]

    def dish(K, r):
        return [plt(ngon(5, r), 1.2, c=K.l, pitch=28), plt(ngon(5, r * 0.66, 36), 1, y=1, c="#88a8b8", e=0.06, pitch=28), cry(1.4, 6, 0, 5, 0, K.g, 0.5, seg=5, pitch=60)]

    def arm(K, l):
        return [can(0.9, l, c=K.d, rot=90, seg=6), row(4, l * 0.24, lambda x, i: cry(1.6, 6, x, -2.4, 0, K.a if i % 2 else K.l, 0.1, seg=5, pitch=-90))]

    def rim(K, r):
        return around(10, r, lambda x, z, a: [cyl(r * 0.13, 3, x, 0, z, K.b, seg=5, r2=r * 0.16), cry(1.7, 7, x, 5, z, K.a if int(a) % 72 else K.g, 0.1 if int(a) % 72 else 0.4, seg=5, pitch=80, rot=a)])

    def gun(K):
        return [cyl(5.6, 4, c=K.b, seg=5), cry(3, 22, 0, 5, -7, K.a, 0.2, seg=6), around(3, 4, lambda x, z, a: tor(3.6 - a / 200, 0.7, 0, 5, -2 - a / 26, K.d, pitch=90, seg=8)), K.mirror(4.4, 0, 6, 7, 40), lit(1.1, 0, 5, -16, K.g)]

    def cargo(K, s):
        return [cyl(s * 0.26, s * 0.34, c=K.b, seg=5, r2=s * 0.4), cry(s * 0.17, s * 0.7, 0, s * 0.6, 0, K.a, 0.12, seg=5, pitch=70)]

    def sheet(K, w, d):
        return [box(w, 0.7, d, c="#88a8b8", e=0.05), box(w * 1.06, 1, 1, z=-d / 2, c=K.d), box(w * 1.06, 1, 1, z=d / 2, c=K.d)]

    def lamp(K, h):
        return [cyl(3.4, 2.6, c=K.b, seg=5), cyl(0.8, h, c=K.d, seg=5), cry(2.2, 9, y=h + 1, c=K.g, e=0.8, seg=5, pitch=90)]

    def wall(K, l):
        return [K.bed(l, 5, n=6)]


def gd_mirrorflower(K, R):
    return [cyl(6, 14, c=K.b, seg=5), around(7, 14, lambda x, z, a: [beam(x * 0.2, 10, z * 0.2, x * 0.7, 14, z * 0.7, 1, K.d), at(plt([(0, -9), (6, -2), (3.4, 9), (-3.4, 9), (-6, -2)], 1, y=16, c=K.l if int(a) % 2 else "#88a8b8", pitch=-20), x, z, rot=a)]), cry(3.4, 13, y=20, c=K.g, e=0.5, seg=6, pitch=90)]


def gd_trellis(K, R):
    return [row(4, 13, lambda x, i: [beam(x, 0, -20, x, 14, -9, 1, K.d), beam(x, 0, 20, x, 14, 9, 1, K.d), beam(x, 14, -9, x, 14, 9, 1, K.d)]), row(5, 5, lambda z, i: box(42, 0.8, 0.8, 0, 14, z, K.d)), row(6, 7.4, lambda x, i: cry(2.6, 12 + i % 3 * 2, x, 9, (i % 3 - 1) * 6, K.a if i % 2 else K.g, 0.12 if i % 2 else 0.35, seg=5, pitch=80, rot=i * 50)), K.bed(44, 6, 0, 0, 0, 6)]


def gd_greatcrystal(K, R):
    return [cyl(28, 3, c=K.c, seg=5), around(5, 24, lambda x, z, a: K.mirror(7, x, z, 13, -26, a + 180)), cry(9, 42, y=22, c=K.a, e=0.16, seg=6, pitch=88), around(5, 9, lambda x, z, a: cry(3.4, 17, x, 8, z, K.a if int(a) % 144 else K.g, 0.2, seg=5, pitch=60, rot=a), 36), cyl(13, 4, y=2, c=K.b, seg=5)]


def gd_seedbath(K, R):
    return [cyl(20, 4, c=K.b, seg=5), cyl(16, 0.8, y=4, c="#3f7a74", e=0.2, seg=5), around(5, 9, lambda x, z, a: cry(2, 8, x, 7, z, K.g, 0.3, seg=5, pitch=90)), beam(-19, 3, 8, 0, 20, 0, 1.2, K.d), beam(19, 3, 8, 0, 20, 0, 1.2, K.d), beam(0, 3, -20, 0, 20, 0, 1.2, K.d), plt(ngon(5, 6), 1, y=20.6, c=K.l)]


def gd_potrow(K, R):
    return [row(3, 7, lambda x, i: at(K.cargo(8), x, i % 2 * 4 - 2))]
