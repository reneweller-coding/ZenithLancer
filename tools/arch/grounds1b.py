"""More peoples of part one's own grounds (see grounds1.py): the sea's, the towns', the wood's, the lattice's, Vael's."""
from kit import *
from schemes import missile, spinning, legs


# ---------------------------------------------------------------------------------------------------- the reef
@world
class Rf(Kit):
    """The mother reef: coral grown into use. Fans, brain corals, tubes in bunches, clams; net floats between them."""
    c, d, l, a, b, g, w = "#9a5f66", "#3f3a48", "#c49a86", "#d08a4a", "#5f7f74", "#90ffe8", "#ffb050"
    skin = "grown"

    def fan(K, r, x=0, z=0, y=0, c=None, lean=24, rot=0):
        return at([plt([(0, r * 0.5), (-r * 0.8, r * 0.1), (-r, -r * 0.4), (-r * 0.4, -r), (r * 0.3, -r * 0.94), (r * 0.94, -r * 0.5), (r * 0.8, r * 0.1)], 1.4, c=c or K.c, pitch=lean),
                   row(3, 1, lambda q, i: at(box(1, 1, r * 1.1, 0, 0.8, -r * 0.3, K.l, pitch=lean), rot=q * 34))], x, z, y, rot=rot)

    def brain(K, r, x=0, z=0, c=None):
        return [dom(r, x, 0, z, c or K.b, ry=r * 0.7), row(3, r * 0.5, lambda q, i: tor(r * (0.95 - 0.12 * abs(i - 1)), 0.8, x + q, 0, z, K.d, roll=90))]

    def tubes(K, n, r, h, x=0, z=0, c=None):
        return around(n, r, lambda px, pz, a: [cyl(r * 0.42, h * (0.7 + (int(a) * 7 % 5) * 0.1), px + x, 0, pz + z, c or K.a, r2=r * 0.5, seg=8), cyl(r * 0.36, 0.8, px + x, h * (0.7 + (int(a) * 7 % 5) * 0.1), pz + z, K.d, seg=8)])

    def house(K, w, d, h=14):
        return [sph(0, c=K.d, rx=w * 0.5, ry=3, rz=d * 0.5), K.brain(w * 0.26, w * 0.18, d * 0.16), K.brain(w * 0.18, -w * 0.24, -d * 0.24, K.c), K.fan(w * 0.24, -w * 0.18, d * 0.2, h * 0.7, K.c), K.tubes(3, w * 0.1, h, w * 0.24, -d * 0.28), lit(1.5, w * 0.18, h * 0.5, -d * 0.1, K.g), lit(1.4, -w * 0.24, h * 0.34, -d * 0.42, K.g)]

    def hut(K, r, h=11):
        return [K.brain(r, 0, 0), cyl(r * 0.3, 2, y=r * 0.64, c=K.l, seg=8), lit(1.4, 0, r * 0.3, -r, K.g)]

    def base(K, r):
        return [sph(0, c=K.d, rx=r, ry=4, rz=r, noise=0.14, s="rock"), around(5, r * 0.84, lambda x, z, a: sph(r * 0.17, x, 3, z, K.b if int(a) % 144 else K.a, seg=8))]

    def mast(K, h):
        return [cyl(3, h * 0.6, c=K.l, r2=1.4, seg=8), row(3, 1, lambda q, i: beam(0, h * (0.4 + i * 0.12), 0, q * h * 0.24 + (0 if q else h * 0.16), h * (0.76 + i * 0.1), -h * 0.12 + i * h * 0.1, 1.6, K.c)), row(3, 1, lambda q, i: sph(2, q * h * 0.24 + (0 if q else h * 0.16), h * (0.78 + i * 0.1), -h * 0.12 + i * h * 0.1, K.g if i == 1 else K.a, 0.8 if i == 1 else 0, seg=8))]

    def tank(K, r):   # a clam
        return [cyl(r, r * 0.4, c=K.d, seg=9, r2=r * 1.02), dom(r * 0.94, 0, r * 0.4, r * 0.16, K.l, ry=r * 0.5, pitch=16), row(5, 1, lambda q, i: at(box(1.2, 1, r * 1.5, 0, r * 0.86, 0, K.c, pitch=16), rot=q * 17)), sph(r * 0.2, 0, r * 0.44, -r * 0.8, K.g, 0.7, seg=8)]

    def dish(K, r):
        return [K.fan(r, 0, 0, 0, K.b, 20), lit(1.3, 0, 2, 0, K.g)]

    def arm(K, l):
        return [horn(2.4, l * 0.56, -l * 0.26, 0, 0, K.c, rot=-90), horn(2.4, l * 0.56, l * 0.26, 0, 0, K.c, rot=90), sph(2.6, c=K.l, seg=8)]

    def rim(K, r):
        return around(9, r, lambda x, z, a: sph(0, x, 0, z, [K.c, K.b, K.a][int(a / 40) % 3], rx=r * 0.2, ry=3 + int(a) % 4, rz=r * 0.17, rot=a))

    def gun(K):
        return [K.brain(6, 0, 3), con(3.6, 17, 0, 4, -8, K.a, r2=2.2), tor(2.6, 1, 0, 4, -15, K.l, pitch=90, seg=8), sph(1.8, 0, 4, -15.6, K.g, 0.8, seg=8), both(horn(1.4, 9, 5, 4, -4, K.c))]

    def cargo(K, s):
        return [sph(0, y=s * 0.2, c=K.b, rx=s * 0.34, ry=s * 0.3, rz=s * 0.46), tor(s * 0.36, 0.7, y=s * 0.2, c=K.l, seg=8), sph(s * 0.12, s * 0.3, s * 0.4, 0, K.a, seg=8)]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, 0), (-w * 0.3, -d * 0.5), (w * 0.3, -d * 0.44), (w * 0.5, 0), (w * 0.24, d * 0.5), (-w * 0.3, d * 0.4)], 1, c=K.c), box(w * 0.8, 0.8, 1, y=0.7, c=K.l)]

    def lamp(K, h):
        return [sph(0, c=K.b, rx=4, ry=3, rz=4), beam(0, 0, 0, 1.4, h, -1, 1.4, K.c), sph(2.4, 1.6, h + 1, -1.2, K.g, 0.9, seg=8)]

    def wall(K, l):
        return [row(5, l / 5, lambda x, i: sph(0, x, 0, i % 2 * 2 - 1, K.c if i % 2 else K.b, rx=l * 0.13, ry=6 - i % 2 * 2, rz=2.6))]


def rf_clamgarden(K, R):
    return [around(4, 13, lambda x, z, a: at(K.tank(9), x, z, rot=a), 45), sph(0, c=K.d, rx=22, ry=2.4, rz=22), K.tubes(3, 3.4, 13)]


def rf_nethouse(K, R):   # nets hung over a ring of coral stumps, floats at their edge
    return [around(6, 20, lambda x, z, a: [cyl(3, 11, x, 0, z, K.c, r2=2, seg=8), sph(2.4, x, 12, z, K.a, seg=8), beam(x, 11, z, 0, 17, 0, 0.6, K.l)]), around(3, 1, lambda x, z, a: tor(7 + a / 24, 0.5, 0, 16 - a / 60, 0, K.l)), K.brain(8), cyl(1.4, 18, c=K.d, seg=6)]


def rf_fanhall(K, R):
    return [sph(0, c=K.d, rx=27, ry=4, rz=25), row(4, 11, lambda z, i: at(K.fan(17 - i * 1.4, 0, 0, 12 + i * 1.6, [K.c, K.b, K.a, K.c][i], 34), 0, z + 5)), both(K.tubes(3, 4, 13, 22, 10)), both(lit(1.5, 12, 7, -21, K.g))]


def rf_tubeorgan(K, R):
    return [row(7, 6, lambda x, i: [cyl(3.6, 13 + (i * 5) % 7 * 3, x, 0, abs(i - 3) * 2.4 - 4, K.a if i % 2 else K.l, r2=4.2, seg=9), cyl(3, 0.8, x, 13 + (i * 5) % 7 * 3, abs(i - 3) * 2.4 - 4, K.d if i % 3 else K.g, 0 if i % 3 else 0.5, seg=9)]), K.brain(9, -8, 15), K.brain(7, 9, 16, K.c), sph(0, z=3, c=K.d, rx=24, ry=3, rz=20)]


def rf_seafloat(K, R):
    return [sph(4, 0, 2, 0, K.a, seg=9), sph(3, 7, 1.4, 4, K.a, seg=8), sph(3, -6, 1.4, 5, K.l, seg=8), beam(0, 2.6, 0, 7, 2, 4, 0.8, K.d), beam(0, 2.6, 0, -6, 2, 5, 0.8, K.d), lit(1.2, 0, 6, 0, K.g)]


# ---------------------------------------------------------------------------------------------------- the sunken archive
@world
class Sa(Kit):
    """The sunken archive: colonnades and stairs of an old library, its roofs broken open, green light in the reading rooms."""
    c, d, l, a, b, g, w = "#6f8480", "#2f4048", "#a4b4a4", "#8a7a44", "#50685f", "#b0ff90", "#ffd060"

    def cols(K, w, d, h, n=4):
        return both(row(n, d / n, lambda z, i: [cyl(1.8, h, w / 2, 0, z, K.l, seg=8), box(4.4, 1.2, 4.4, w / 2, h, z, K.c)]))

    def house(K, w, d, h=14):
        return [box(w * 0.98, 2, d * 0.98, c=K.b), K.cols(w * 0.82, d * 0.8, h * 0.7), box(w * 0.94, 1.8, d * 0.34, y=h * 0.8, z=d * 0.28, c=K.c), box(w * 0.94, 1.8, d * 0.2, y=h * 0.8, z=-d * 0.32, c=K.c, rot=4), box(w * 0.5, 0.8, d * 0.3, y=2.2, z=-d * 0.06, c=K.g, e=0.28),
                box(w * 0.3, h * 0.36, d * 0.12, y=2, z=-d * 0.06, c=K.a), cyl(w * 0.12, h * 0.4, y=h * 0.9, z=d * 0.28, c=K.l, seg=8, r2=w * 0.09)]

    def hut(K, r, h=12):
        return [cyl(r, 1.6, c=K.b, seg=8), around(6, r * 0.76, lambda x, z, a: cyl(1.2, h * 0.6, x, 1, z, K.l, seg=6)), tor(r * 0.76, 1.6, y=h * 0.66, c=K.c), cyl(r * 0.5, 0.8, y=1.8, c=K.g, e=0.4, seg=8), box(r * 0.7, 1.2, r * 1.5, y=h * 0.72, c=K.c, rot=20)]

    def base(K, r):
        return [cyl(r * 1.05, 1.4, c=K.b, seg=8), cyl(r * 0.84, 1.4, y=1.3, c=K.c, seg=8), cyl(r * 0.6, 0.8, y=2.4, c=K.d, seg=8)]

    def mast(K, h):
        return [box(8, 3, 8, c=K.b), cyl(2.6, h * 0.8, y=2, c=K.l, seg=8, r2=2), box(7, 1.6, 7, y=h * 0.8, c=K.c, rot=10), sph(3, y=h * 0.92, c=K.a), K.top(h + 1.5)]

    def tank(K, r):
        return [cyl(r, r * 0.6, c=K.c, seg=8), cyl(r * 0.8, 0.8, y=r * 0.6, c="#3a8a70", e=0.2, seg=8), around(4, r * 0.92, lambda x, z, a: [cyl(1.4, r * 1.2, x, 0, z, K.l, seg=6)], 45), tor(r * 0.94, 1.2, y=r * 1.2, c=K.b, seg=8)]

    def dish(K, r):
        return [plt(ngon(8, r), 1.4, c=K.c, pitch=20), plt(ngon(8, r * 0.7), 0.8, y=1, c="#3a8a70", e=0.12, pitch=20), beam(-r * 0.8, 2, 0, r * 0.8, 2, 0, 1, K.a)]

    def arm(K, l):
        return [box(l, 1.8, 3.4, y=-0.8, c=K.c), row(4, l * 0.24, lambda x, i: box(l * 0.14, 1.2, 4.4, x, 0.9, 0, K.l if i != 2 else K.b, rot=0 if i != 2 else 14))]

    def rim(K, r):
        return around(8, r, lambda x, z, a: [cyl(1.5, 9 if int(a) % 135 else 4, x, 0, z, K.l, seg=6)] + ([box(r * 0.7, 1.6, 3, x, 9, z, K.c, rot=a + 22)] if int(a) in (0, 45, 180, 225) else []))

    def gun(K):
        return [box(10, 5, 9, z=1, c=K.b), box(12, 1.4, 11, y=5, z=1, c=K.c), tube(1.7, 16, 0, 3.6, -10, K.a), both(cyl(1.2, 7, 5, 0, -3, K.l, seg=6)), lit(1.1, 0, 7.4, 1, K.g)]

    def cargo(K, s):
        return [row(3, s * 0.3, lambda x, i: box(s * 0.24, s * (0.5 - i * 0.09), s * 0.8, x, 0, 0, [K.a, K.c, "#6a4a3a"][i], rot=i * 5))]

    def sheet(K, w, d):
        return [box(w, 1.4, d, c=K.c), box(w * 0.7, 0.7, d * 0.7, y=1.2, c="#3a8a70", e=0.12)]

    def lamp(K, h):
        return [box(4, 1.6, 4, c=K.b), cyl(1.1, h, c=K.a, seg=6), dom(3.4, y=h - 0.6, c="#3a8a70", ry=2.4, e=0.4), lit(1.2, 0, h - 1.4, -2, K.g)]

    def wall(K, l):
        return [box(l, 2, 3.6, c=K.b), row(5, l / 5, lambda x, i: cyl(1, 5, x, 1, 0, K.l, seg=6)), box(l * 0.66, 1.4, 3, -l * 0.17, 6, 0, K.c)]


def sa_rotunda(K, R):
    return [cyl(29, 2, c=K.b), cyl(25, 1.6, y=1.8, c=K.c), around(10, 21, lambda x, z, a: [cyl(1.8, 13, x, 3, z, K.l, seg=8)]), row(5, 1, lambda q, i: at(box(13, 2, 5, 0, 16, -21, K.c), rot=q * 36 + 160)), cyl(10, 1, y=3.4, c=K.g, e=0.35), around(5, 13, lambda x, z, a: box(9, 6, 3, x, 3, z, K.a, rot=a), 20), dom(6, y=3, c=K.b, ry=5)]


def sa_stairwell(K, R):   # a stair that winds down into the dark
    return [box(44, 5, 44, c=K.c), cyl(18, 0.8, y=5, c="#0e1a1e"), around(12, 12, lambda x, z, a: box(6.4, 0.8, 12, x, 5.8 + a / 90, z, dim(K.l, 0.4 + a / 560), rot=a)), cyl(4, 9, c=K.a, seg=8), lit(1.6, 0, 10, 0, K.g), around(4, 27, lambda x, z, a: cyl(2, 9, x, 3, z, K.l, seg=8), 45)]


def sa_shelfstreet(K, R):
    return [box(48, 1.6, 50, c=K.b), row(4, 12, lambda x, i: [box(4, 11, 40 - i % 2 * 9, x, 1, i % 2 * 4, K.c), row(5, 7, lambda z, j: box(4.6, 1.2, 4, x, 11.6, z + i % 2 * 4, [K.a, "#6a4a3a", K.l][(i + j) % 3]))]), row(3, 12, lambda x, i: box(2, 0.8, 36, x, 1.6, 0, K.g, 0.25))]


def sa_fallencolumn(K, R):
    return [row(4, 8, lambda z, i: can(4.4, 7, i * 1.4 - 2, 4, z, K.l if i % 2 else K.c, rot=i * 9 - 12, seg=9)), cyl(6, 5, -12, 0, 14, K.l, seg=9), box(13, 3, 13, -12, 0, 14, K.b, rot=12), box(11, 3, 11, 9, 1, -17, K.c, rot=30, pitch=14), lit(1.3, -12, 6, 14, K.g)]


def sa_book(K, R):   # a stone book, open
    return [both(box(9, 2, 14, 4.6, 1, 0, K.l, roll=12)), both(row(4, 2.6, lambda z, i: box(6, 0.6, 0.8, 4.6, 3.4, z, K.d, roll=12))), box(2, 1.6, 15, c=K.a)]


# ---------------------------------------------------------------------------------------------------- markets and old towns
@world
class Mk(Kit):
    """Old towns: crooked brick houses with hips of tile round courts, washing lines and awnings over every gap."""
    c, d, l, a, b, g, w = "#8a4f3c", "#3a2d2a", "#a4917a", "#3f7f8a", "#a8843c", "#ffd890", "#ff5040"

    def hip(K, w, d, h, x=0, z=0, c=None, rot=0):
        """A house with a hipped roof."""
        s = min(w, d)
        return at([box(w * 0.9, h * 0.6, d * 0.9, c=K.l), box(w, h * 0.5, d, y=h * 0.58, c=c or K.c, t=0.62), box(max(1.4, w - s * 0.9), 1, max(1.4, d - s * 0.9), y=h * 1.07, c=K.d)], x, z, rot=rot)

    def awning(K, w, d, x=0, z=0, y=6, rot=0, c=None):
        return at([row(4, w / 4, lambda q, i: box(w / 4, 0.7, d, q, 0, 0, (c or K.a) if i % 2 else K.l, pitch=-12))], x, z, y, rot=rot)

    def house(K, w, d, h=15):
        return [K.hip(w * 0.5, d * 0.5, h, -w * 0.22, d * 0.24, K.c, 3), K.hip(w * 0.42, d * 0.54, h * 0.8, w * 0.27, d * 0.18, K.b, -4), K.hip(w * 0.36, d * 0.42, h * 0.66, -w * 0.28, -d * 0.24, K.c, -5), K.awning(w * 0.44, d * 0.28, w * 0.2, -d * 0.32), box(w * 0.94, 0.8, d * 0.94, c=K.d), box(2.6, h * 1.5, 2.6, -w * 0.1, 0, d * 0.36, K.d), lit(1.3, 0, 5, -d * 0.12, K.g)]

    def hut(K, r, h=12):
        return [K.hip(r * 1.7, r * 1.6, h, 0, 0, K.c, 6), K.awning(r * 1.2, r * 0.6, 0, -r * 0.96, 5), lit(1.1, r * 0.7, 6, -r, K.g)]

    def base(K, r):
        return [box(r * 1.8, 2.4, r * 1.8, c=K.l), row(4, r * 0.42, lambda x, i: box(r * 0.36, 0.7, r * 1.7, x, 2.3, 0, K.c if i % 2 else K.d))]

    def mast(K, h):
        return [K.hip(9, 9, h * 0.4, 0, 0, K.c, 8), box(1.4, h * 0.6, 1.4, y=h * 0.4, c=K.d), box(h * 0.3, 1, 1, y=h * 0.8, c=K.b, rot=30), box(1, 1, h * 0.3, y=h * 0.7, c=K.b, rot=30), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 0.86, r * 1.1, c=K.b, seg=8), cyl(r, r * 0.6, y=r * 1.1, c=K.c, seg=8, r2=r * 0.1), around(4, r * 0.8, lambda x, z, a: box(1.6, r * 1.1, 1.6, x * 1.2, 0, z * 1.2, K.d), 45)]

    def dish(K, r):
        return [cyl(r, 1.2, c=K.l, seg=8, r2=r * 0.86, pitch=30), box(r * 1.7, 0.9, 1, y=1, c=K.a, pitch=30), box(1, 0.9, r * 1.7, y=1, c=K.a, pitch=30)]

    def arm(K, l):
        return [box(l, 0.8, 0.8, c=K.d), row(5, l * 0.18, lambda x, i: box(l * 0.12, 0.6, 5, x, -1, i % 2 - 0.5, [K.a, K.l, K.c, K.b, K.a][i], roll=8))]

    def rim(K, r):
        return around(6, r, lambda x, z, a: [at(K.awning(r * 0.7, r * 0.34, 0, 0, 5, 0, [K.a, K.b, K.c][int(a / 60) % 3]), x, z, rot=a)])

    def gun(K):
        return [box(10, 5, 10, c=K.l), box(12, 3, 12, y=5, c=K.c, t=0.5), tube(1.5, 15, 2, 3.4, -11, K.d, m=1), lit(1, 0, 8.6, 0, K.w)]

    def cargo(K, s):
        return [box(s * 0.7, s * 0.4, s * 0.6, c=K.b), row(3, s * 0.2, lambda x, i: sph(s * 0.13, x, s * 0.46, 0, [K.c, K.a, "#6a8a3a"][i], seg=8))]

    def sheet(K, w, d):
        return [row(5, w / 5, lambda q, i: box(w / 5, 0.7, d, q, 0, 0, K.a if i % 2 else K.l))]

    def lamp(K, h):
        return [box(3.4, 1.4, 3.4, c=K.l), box(1, h, 1, c=K.d), box(3.4, 3.4, 3.4, y=h, c=K.g, e=0.9), box(4.6, 1.4, 4.6, y=h + 3.4, c=K.c, t=0.7)]

    def wall(K, l):
        return [box(l, 5, 3, c=K.l), row(5, l / 5, lambda x, i: box(l * 0.17, 1.4, 4.2, x, 5, 0, K.c if i % 2 else K.b, t=0.3))]


def mk_court(K, R):
    return [K.hip(56, 13, 12, 0, 21), K.hip(13, 32, 13, -21, -1, K.b), K.hip(13, 30, 11, 21, -1), K.hip(20, 12, 10, -17, -22, K.c), K.hip(18, 12, 12, 18, -22, K.b), box(30, 0.8, 30, c=K.d), cyl(5, 4, c=K.l, seg=8), cyl(3.6, 0.8, y=4, c="#3a7a8a", e=0.2, seg=8), at(K.arm(30), 0, 7, 11), lit(1.4, 0, 6, -20, K.g)]


def mk_bazaar(K, R):   # one long roof of cloth, stalls below
    return [row(5, 9, lambda z, i: K.awning(40 - i % 2 * 6, 8.6, 0, z, 8 + i % 2 * 1.6, 0, [K.a, K.b, K.c, "#6a7a3a", K.a][i])), both(row(3, 15, lambda z, i: box(1.2, 9, 1.2, 21, 0, z, K.d))), row(3, 12, lambda x, i: at(K.cargo(8), x, -23)), lit(1.4, 0, 12, 0, K.g)]


def mk_gatetower(K, R):
    return [K.hip(17, 17, 26, 0, 0, K.c, 4), both(K.hip(15, 11, 13, 17, 0, K.b)), box(10, 1, 40, c=K.l), box(7, 8, 1.2, y=1, z=-8.4, c=K.d), sph(2, y=30, c=K.a, seg=8), both(at(K.lamp(10), 7, -17))]


def mk_washlines(K, R):
    return [both(K.hip(13, 40, 13, 17, 0, K.c)), row(4, 9, lambda z, i: [beam(-11, 11, z, 11, 11, z, 0.6, K.d), row(4, 4.6, lambda x, j: box(3.4, 0.6, 5, x, 10, z, [K.a, K.l, K.b, K.c][(i + j) % 4], roll=6))])]


def mk_barrow(K, R):
    return [box(9, 3, 12, y=2.6, c=K.b), both(can(3.4, 1.4, 5.4, 3, 2, K.d, rot=90, seg=9)), row(3, 2.8, lambda x, i: sph(1.8, x, 6, -1, [K.c, K.a, "#6a8a3a"][i], seg=8)), both(beam(3, 3, 6, 3, 1, 12, 0.8, K.d)), K.awning(9, 8, 0, 1, 9)]


# ---------------------------------------------------------------------------------------------------- Kalmar's barracks
@world
class Kb(Kit):
    """Kalmar's troops: half-round huts in ranks, blast walls bent like brackets, nets on poles, everything numbered in white."""
    c, d, l, a, b, g, w = "#5c6448", "#2e3328", "#8a8f74", "#b8a24a", "#6e5f46", "#ffe8a0", "#ff4030"

    def nissen(K, r, l, x=0, z=0, rot=0, c=None):
        """A half-round hut."""
        return at([can(r, l, c=c or K.c, seg=12), row(3, l * 0.3, lambda q, i: can(r + 0.5, 1.2, 0, 0, q, K.d, seg=12)), box(r * 1.1, r * 0.7, 0.9, z=-l / 2, c=K.b), box(1.4, 0.6, l * 0.24, 0, r, l * 0.14, K.l)], x, z, rot=rot)

    def bracket(K, r, x=0, z=0, rot=0, h=6):
        return at([box(r * 1.6, h, 3, z=-r * 0.7, c=K.b, t=0.12), both(box(3, h, r * 1.2, r * 0.8, 0, -r * 0.1, K.b, t=0.12))], x, z, rot=rot)

    def house(K, w, d, h=13):
        r = w * 0.15
        return [box(w * 0.98, 0.8, d * 0.98, c=K.d), row(3, w * 0.32, lambda x, i: K.nissen(r, d * (0.86 - i % 2 * 0.22), x, i % 2 * d * 0.1, 0, K.c if i % 2 else K.b)), box(w * 0.2, 5, 5, 0, 0, -d * 0.4, K.l), lit(1.3, 0, 6, -d * 0.4, K.g)]

    def hut(K, r, h=11):
        return [K.nissen(r * 0.8, r * 2), cyl(r * 0.14, h * 0.5, r * 0.3, h * 0.5, r * 0.5, K.d, seg=6), lit(1.1, 0, r * 0.7, -r * 1.05, K.g)]

    def base(K, r):
        return [cyl(r, 1.6, c=K.b, seg=8), box(r * 1.3, 1.8, r * 1.3, y=1.2, c=K.d), around(4, r * 0.9, lambda x, z, a: box(r * 0.5, 4, 2.4, x, 0, z, K.c, rot=a), 45)]

    def mast(K, h):
        return [box(1.8, h, 1.8, c=K.l), around(3, 1, lambda x, z, a: beam(x * h * 0.3, 0, z * h * 0.3, 0, h * 0.8, 0, 0.6, K.d)), box(h * 0.3, h * 0.12, 0.9, h * 0.1, h * 0.76, 0, K.a), box(6, 1.4, 6, y=h * 0.5, c=K.c), K.top(h + 1)]

    def tank(K, r):
        return [K.bracket(r * 1.2, 0, 0), can(r * 0.62, r * 1.7, 0, r * 0.62, r * 0.1, K.l, seg=12), row(2, r, lambda z, i: can(r * 0.66, 1.4, 0, r * 0.62, z + r * 0.1, K.a, seg=12))]

    def dish(K, r):
        return [plt([(-r, -r * 0.3), (-r * 0.5, -r * 0.6), (r * 0.5, -r * 0.6), (r, -r * 0.3), (r * 0.6, r * 0.5), (-r * 0.6, r * 0.5)], 1.6, c=K.c, pitch=26), row(4, r * 0.42, lambda x, i: box(0.8, 0.9, r * 0.9, x, 1, 0, K.l, pitch=26)), lit(1.1, 0, 5, 0, K.w)]

    def arm(K, l):
        return [box(l, 1.6, 2, y=-0.8, c=K.c), row(2, l * 0.7, lambda x, i: box(l * 0.12, 2.4, 4, x, -1.2, 0, K.a)), box(l * 0.3, 1, 1, y=1, c=K.l)]

    def rim(K, r):
        return around(3, r * 0.6, lambda x, z, a: K.bracket(r * 0.66, x, z, a))

    def gun(K):
        return [box(9, 4, 12, z=1, c=K.c, t=0.1), box(12, 6, 1.6, y=2, z=-4, c=K.b, pitch=-14), tube(1.6, 19, 0, 5, -11, K.d), cyl(2.6, 1.4, 2, 4, 4, K.l, seg=8), box(1, 0.8, 5, -2.6, 4, 3, K.a), lit(1, 3, 6, 5, K.w)]

    def cargo(K, s):
        return [row(2, s * 0.44, lambda x, i: box(s * 0.36, s * 0.34, s * 0.84, x, 0, 0, K.c if i else K.b)), box(s * 0.36, s * 0.3, s * 0.8, 0, s * 0.34, 0, K.c), box(s * 0.12, 0.7, s * 0.4, 0, s * 0.64, 0, K.a)]

    def sheet(K, w, d):   # a net
        return [plt([(-w * 0.5, -d * 0.4), (-w * 0.1, -d * 0.5), (w * 0.5, -d * 0.36), (w * 0.44, d * 0.5), (-w * 0.2, d * 0.42), (-w * 0.5, d * 0.5)], 0.8, c=K.c, s="plain"), row(3, w * 0.28, lambda x, i: plt([(-3, -2), (2, -3), (3, 2), (-1, 3)], 1, x, 0.4, (i - 1) * d * 0.2, K.b if i % 2 else K.d, s="plain"))]

    def lamp(K, h):
        return [box(1.2, h, 1.2, c=K.d), box(6, 2.4, 2, y=h, c=K.c), both(lit(1.3, 1.8, h + 1.2, -1.4, K.g)), box(4, 1.4, 4, c=K.b)]

    def wall(K, l):
        return [row(3, l / 3, lambda x, i: box(l * 0.32, 5, 3.4, x, 0, i % 2 * 2.4 - 1.2, K.b if i % 2 else K.c, t=0.14))]


def kb_revetment(K, R):   # an aircraft in its pen
    return [K.bracket(30, 0, 6, 180, 8), box(44, 0.8, 46, c=K.d), hul(40, 7, 7, 0, 4, -2, K.l, shape="needle"), plt([(0, -8), (21, 7), (21, 11), (0, 8), (-21, 11), (-21, 7)], 1.4, y=4.4, c=K.c), both(fin(6, 9, 5, 4, 5, 13, K.c, sweep=4)), box(3, 1, 6, y=7.4, z=-9, c=K.g, e=0.3), at(K.cargo(9), 17, -17)]


def kb_towerstrip(K, R):   # the tower by the runway
    return [box(20, 0.8, 52, 14, 0, 0, K.d), row(5, 10, lambda z, i: box(1.6, 0.6, 6, 14, 0.7, z, K.l)), box(13, 9, 17, -12, 0, 4, K.c), box(8, 22, 8, -12, 0, 2, K.b), box(14, 5, 14, -12, 22, 2, K.d, t=-0.2), box(15, 1.2, 15, -12, 27, 2, K.c), box(12, 2, 0.8, -12, 24, -5.4, K.g, 0.7), K.top(31, 1.4, x=-12, z=2), row(4, 13, lambda z, i: lit(1, 24.6, 1.6, z, K.g))]


def kb_fuelpit(K, R):
    return [row(2, 26, lambda z, i: K.bracket(17, 0, z, 180 if i else 0, 6)), row(3, 12, lambda x, i: can(5, 23, x, 4, 0, K.l if i % 2 else K.c, seg=12)), box(40, 1.4, 2, y=9, c=K.a), box(48, 0.8, 50, c=K.d), lit(1.4, 19, 9, -14, K.g)]


def kb_drillyard(K, R):
    return [box(48, 0.8, 48, c=K.b), both(K.nissen(6, 40, 18, 2)), box(1.4, 0.6, 36, y=0.6, c=K.l), row(4, 9, lambda z, i: box(18, 0.6, 1, 0, 0.6, z, K.l)), at(K.mast(28), 0, -20), K.nissen(6, 22, 0, 20, 90, K.b)]


def kb_kerbs(K, R):
    return [row(3, 6, lambda x, i: [box(4.4, 4.4, 4.4, x, 0, i % 2 * 3 - 1.5, K.b if i % 2 else K.c, t=0.4), box(2, 0.6, 2, x, 4.4, i % 2 * 3 - 1.5, K.l)])]


# ---------------------------------------------------------------------------------------------------- New Maren, taken by the hive
@world
class Nm(Kit):
    """New Maren: a small town's plain square houses, each with the hive's combs burst out of its roof."""
    c, d, l, a, b, g, w = "#7a7f86", "#3a3336", "#a3a6a4", "#b8762c", "#6a4a34", "#ffb040", "#ff5040"

    def comb(K, r, x=0, z=0, y=0, n=6):
        """Cells grown round one cell."""
        return at([cyl(r * 0.42, r * 0.9, c=K.a, seg=6), cyl(r * 0.3, 0.7, y=r * 0.9, c=K.g, e=0.4, seg=6), around(n, r * 0.74, lambda px, pz, a: [cyl(r * 0.42, r * (0.45 + int(a) % 7 * 0.07), px, 0, pz, K.b if int(a) % 120 else K.a, seg=6)])], x, z, y)

    def box_(K, w, d, h, x=0, z=0, rot=0):
        return at([box(w, h, d, c=K.c), box(w * 0.9, 0.7, d * 0.9, y=h, c=K.l), box(w * 1.04, 1.4, 1.4, y=h - 0.4, z=-d / 2, c=K.d)], x, z, rot=rot)

    def house(K, w, d, h=13):
        return [K.box_(w * 0.5, d * 0.86, h, -w * 0.22, 0), K.box_(w * 0.36, d * 0.5, h * 0.7, w * 0.26, d * 0.16), K.comb(w * 0.22, -w * 0.16, d * 0.1, h * 0.9), K.comb(w * 0.15, w * 0.24, -d * 0.24, 0), beam(w * 0.02, h, d * 0.1, w * 0.26, h * 0.7, d * 0.1, 3, K.b), lit(1.3, -w * 0.3, h * 0.5, -d * 0.45, K.g)]

    def hut(K, r, h=11):
        return [K.box_(r * 1.5, r * 1.5, h * 0.7), K.comb(r * 0.66, r * 0.2, r * 0.2, h * 0.6)]

    def base(K, r):
        return [box(r * 1.6, 2.6, r * 1.6, c=K.d), around(6, r * 0.84, lambda x, z, a: cyl(r * 0.28, 2 + int(a) % 4, x, 0, z, K.b if int(a) % 120 else K.a, seg=6))]

    def mast(K, h):
        return [box(2, h, 2, c=K.l), sph(0, y=h * 0.4, c=K.b, rx=3.4, ry=h * 0.24, rz=3.4), box(h * 0.36, 1, 1.4, y=h * 0.86, c=K.c), sph(2.4, h * 0.14, h * 0.8, 0, K.g, 0.6, seg=8), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 0.8, r * 1.4, c=K.c, seg=9), cyl(r * 0.84, 1, y=r * 1.1, c=K.d, seg=9), K.comb(r * 0.6, 0, 0, r * 1.2), sph(0, r * 0.7, 2, r * 0.3, K.b, rx=r * 0.4, ry=r * 0.6, rz=r * 0.4)]

    def dish(K, r):
        return [cyl(r, 1.4, c=K.l, seg=9, pitch=26), K.comb(r * 0.5, 0, 0, 0)]

    def arm(K, l):
        return [box(l, 1.8, 2.2, y=-1, c=K.l), sph(0, -l * 0.2, 0, 0, K.b, rx=l * 0.14, ry=2.4, rz=2.6), sph(0, l * 0.24, 0, 0, K.a, rx=l * 0.1, ry=2.2, rz=2.4)]

    def rim(K, r):
        return around(10, r, lambda x, z, a: cyl(r * 0.22, 2 + int(a) % 5, x, 0, z, K.a if int(a) % 108 else K.b, seg=6) if int(a) % 72 else box(r * 0.4, 5, 2, x, 0, z, K.c, rot=a))

    def gun(K):
        return [box(9, 5, 9, z=2, c=K.c), K.comb(5, 0, 3, 4), con(3, 15, 0, 4, -8, K.b, r2=2), sph(1.9, 0, 4, -15, K.g, 0.9, seg=8)]

    def cargo(K, s):
        return [box(s * 0.5, s * 0.5, s * 0.5, -s * 0.14, 0, 0, K.c), cyl(s * 0.22, s * 0.44, s * 0.24, 0, s * 0.1, K.a, seg=6), cyl(s * 0.16, 0.7, s * 0.24, s * 0.44, s * 0.1, K.g, 0.5, seg=6)]

    def sheet(K, w, d):
        return [box(w, 0.8, d, c=K.l), plt(ngon(6, min(w, d) * 0.4), 1, w * 0.2, 0.4, 0, K.a)]

    def lamp(K, h):
        return [box(1.4, h, 1.4, c=K.l), box(6, 1, 1.6, 2, h, 0, K.l), sph(2.6, 4.4, h - 1.4, 0, K.g, 0.7, seg=8), sph(0, c=K.b, rx=3.4, ry=3, rz=3.4, seg=8)]

    def wall(K, l):
        return [box(l * 0.44, 5, 2.4, -l * 0.26, 0, 0, K.c), row(4, l * 0.13, lambda x, i: cyl(l * 0.08, 5 - i, x + l * 0.24, 0, i % 2 * 2 - 1, K.a if i % 2 else K.b, seg=6))]


def nm_burstchapel(K, R):
    return [K.box_(22, 40, 14, 0, 4), K.box_(13, 13, 26, 0, -19), K.comb(14, 0, 8, 12), K.comb(8, 0, -19, 25), both(sph(0, 13, 0, 12, K.b, rx=6, ry=9, rz=9)), both(lit(1.4, 6, 8, -26, K.g))]


def nm_cellar(K, R):   # floors torn open down to a brood of lamps
    return [around(4, 21, lambda x, z, a: box(46, 4 + int(a) // 90 % 2 * 3, 6, x, 0, z, K.c, rot=a)), box(36, 0.8, 36, c="#1c1210"), around(7, 11, lambda x, z, a: [sph(0, x, 1, z, K.b, rx=5, ry=4, rz=5), lit(1.7, x, 5, z, K.g)]), K.comb(8), beam(-17, 5, 4, 15, 3, -6, 3, K.l)]


def nm_streetcomb(K, R):
    return [both(row(3, 15, lambda z, i: K.box_(12, 13, 9 + i % 2 * 5, 17, z))), row(5, 8, lambda z, i: K.comb(8 - i % 2 * 2, (i % 2) * 5 - 2.5, z, 0, 5)), both(beam(12, 10, 6, 3, 6, 4, 2.4, K.b))]


def nm_resinpump(K, R):
    return [K.box_(17, 17, 9, -9, 8), can(4, 30, 8, 5, 2, K.l, seg=9), sph(0, 8, 5, -12, K.a, rx=8, ry=8, rz=8), sph(3, 8, 11, -15, K.g, 0.7, seg=8), beam(-9, 9, 8, 8, 9, 4, 2, K.d), K.comb(6, -12, -12)]


# ---------------------------------------------------------------------------------------------------- the Bellstone
@world
class Bs(Kit):
    """The Bellstone: slabs hung in frames so that they ring, prisms split down the middle, all leaning the same way."""
    c, d, l, a, b, g, w = "#5a6a94", "#2a3050", "#98a8cc", "#c8b088", "#7a5a94", "#b8f0ff", "#ffd0f0"
    skin = "crystal"

    def slab(K, w, h, t=3, x=0, z=0, rot=0, c=None, lean=10):
        return at([box(w, h, t, 0, 0, 0, c or K.c, pitch=lean, t=0.2), box(w * 0.6, 1, t * 0.7, 0, h * 0.99, h * 0.09 * (1 if lean > 0 else -1), K.l, pitch=lean)], x, z, rot=rot)

    def split(K, r, h, x=0, z=0, rot=0, c=None):
        """A prism split in two, light in the crack."""
        return at([both(cry(r, h, r * 0.7, h * 0.36, 0, c or K.c, seg=5, pitch=84, roll=-8)), box(1.2, h * 0.5, r * 1.4, c=K.g, e=0.5)], x, z, rot=rot)

    def house(K, w, d, h=17):
        return [plt([(-w * 0.5, -d * 0.2), (-w * 0.1, -d * 0.5), (w * 0.44, -d * 0.36), (w * 0.5, d * 0.24), (0, d * 0.5), (-w * 0.44, d * 0.34)], 2, y=1, c=K.d), row(4, d * 0.2, lambda z, i: K.slab(w * (0.7 - abs(i - 1.5) * 0.12), h - i % 2 * 4, 4, (i % 2 - 0.5) * w * 0.12, z, 8, [K.c, K.b, K.c, K.l][i])), row(3, d * 0.2, lambda z, i: lit(1.3, w * 0.3 * (i - 1), 3, z, K.g))]

    def hut(K, r, h=14):
        return [K.split(r * 0.5, h * 1.3), around(3, r * 0.8, lambda x, z, a: cry(r * 0.2, h * 0.6, x, h * 0.2, z, K.b, seg=5, pitch=70, rot=a)), plt(ngon(5, r), 1.6, y=0.8, c=K.d)]

    def base(K, r):
        return [plt(ngon(7, r), 2.6, y=1.3, c=K.d), plt(ngon(7, r * 0.7, 20), 1, y=2.8, c=K.c)]

    def mast(K, h):
        return [cry(2.6, h * 1.3, y=h * 0.5, c=K.c, seg=5, pitch=88), box(h * 0.3, 1.2, 1.4, y=h * 0.7, c=K.a), both(cry(1.6, h * 0.34, h * 0.14, h * 0.54, 0, K.l, seg=5, pitch=90)), sph(1.8, y=h * 1.1, c=K.g, e=0.9, seg=8)]

    def tank(K, r):
        return [cyl(r, r * 0.7, c=K.d, seg=7, r2=r * 0.84), cyl(r * 0.7, 0.8, y=r * 0.7, c="#4a7ea0", e=0.15, seg=7), around(7, r * 0.88, lambda x, z, a: box(r * 0.6, r * 1.1, 1.8, x, 0, z, K.c if int(a) % 2 else K.b, rot=a, t=0.3))]

    def dish(K, r):
        return [plt([(0, -r), (r * 0.9, -r * 0.3), (r * 0.56, r * 0.8), (-r * 0.56, r * 0.8), (-r * 0.9, -r * 0.3)], 1.4, c=K.c, pitch=24), cry(r * 0.24, r * 1.4, 0, 2, 0, K.l, seg=5, pitch=24), sph(1.8, 0, 5, -r * 0.3, K.g, 0.8, seg=8)]

    def arm(K, l):
        return [box(l, 1.4, 1.8, c=K.a), row(4, l * 0.24, lambda x, i: box(l * 0.12, 7 - i, 1.4, x, -6 + i, 0, K.c if i % 2 else K.l))]

    def rim(K, r):
        return around(7, r, lambda x, z, a: K.slab(r * 0.36, 7 + int(a) % 5, 2, x, z, a, K.b if int(a / 51.4) % 3 == 0 else K.c, 14))

    def gun(K):
        return [K.split(4, 12, 0, 3), both(cry(1.6, 21, 2.2, 4, -8, K.l, seg=5)), box(8, 2, 3, y=3, z=-2, c=K.a), sph(1.8, 0, 4, -14, K.g, 0.9, seg=8)]

    def cargo(K, s):
        return [cry(s * 0.2, s * 0.9, -s * 0.12, s * 0.16, 0, K.c, seg=5, rot=20), cry(s * 0.18, s * 0.7, s * 0.2, s * 0.14, s * 0.1, K.b, seg=5, rot=-34), cry(s * 0.16, s * 0.6, 0, s * 0.4, 0, K.l, seg=5, rot=70)]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, -d * 0.3), (w * 0.3, -d * 0.5), (w * 0.5, d * 0.3), (-w * 0.3, d * 0.5)], 1.2, c=K.c), plt([(-w * 0.3, -d * 0.16), (w * 0.16, -d * 0.3), (w * 0.3, d * 0.16), (-w * 0.16, d * 0.3)], 0.8, y=0.9, c=K.l)]

    def lamp(K, h):
        return [plt(ngon(5, 3.6), 1.4, y=0.7, c=K.d), both(beam(3, 0, 0, 2, h, 0, 1, K.a)), box(5.4, 1, 1.4, y=h, c=K.a), cry(1.6, 8, y=h * 0.7, c=K.g, e=0.7, seg=5, pitch=90)]

    def wall(K, l):
        return [row(5, l / 5, lambda x, i: K.slab(l * 0.17, 5 + i % 2 * 2, 1.8, x, 0, 24, K.c if i % 2 else K.b))]


def bs_carillon(K, R):   # nine slabs in a row by their pitch
    return [box(50, 2, 12, z=0, c=K.d), both(beam(24, 0, 9, 23, 24, 0, 2.4, K.a)), both(beam(24, 0, -9, 23, 24, 0, 2.4, K.a)), box(50, 2, 2.4, y=24, c=K.a), row(9, 4.8, lambda x, i: box(3.6, 20 - i * 1.6, 9 - i * 0.6, x, 3 + i * 1.5, 0, [K.c, K.l, K.b][i % 3])), lit(1.6, 0, 27, 0, K.g)]


def bs_listener(K, R):
    return [K.base(20), around(5, 14, lambda x, z, a: K.slab(11, 22, 3, x, z, a, K.c if int(a) % 144 else K.b, -16)), sph(5, y=12, c=K.g, e=0.5), cyl(1.4, 12, c=K.a, seg=6)]


def bs_gate(K, R):
    return [both(cry(8, 40, 18, 15, 0, K.c, seg=6, pitch=86, roll=6)), both(cry(4, 20, 24, 7, 9, K.b, seg=5, pitch=70, rot=50)), box(27, 3, 4, y=26, c=K.l), row(4, 5.6, lambda x, i: box(3.4, 9 - i % 2 * 3, 1.4, x, 17 + i % 2 * 3, 0, K.a)), box(17, 1, 48, c=K.d), box(2, 0.8, 46, y=1, c=K.g, e=0.4)]


def bs_mindstone(K, R):   # the quarry's mind: a block still in its bed, thinking
    return [box(48, 3, 42, c=K.d, rot=6), box(28, 19, 24, y=2, c=K.c, rot=20, t=0.08), row(4, 6, lambda x, i: at(box(1, 0.8, 20 - i % 2 * 6, x, 21, 0, K.g, 0.6), rot=20)), at(row(2, 13, lambda z, i: box(24, 0.8, 1, 0, 21.2, z, K.g, 0.5)), rot=20), K.slab(17, 13, 5, -19, 12, 60, K.b), K.slab(13, 9, 4, 20, -13, 40, K.l)]


# ---------------------------------------------------------------------------------------------------- the lattice's crown
@world
class Cr(Kit):
    """The crown: curved scales overlapping round a bright hollow, thin gold bows between them, mirrors on hubs."""
    c, d, l, a, b, g, w = "#6a5a86", "#2c2440", "#b0a0c8", "#c8a040", "#46608a", "#fff0b0", "#ff90ff"

    def scale(K, r, x=0, z=0, y=0, rot=0, c=None, lean=24):
        """A scale, its tip outwards (-z)."""
        return at([plt([(0, -r), (r * 0.62, -r * 0.2), (r * 0.5, r * 0.7), (-r * 0.5, r * 0.7), (-r * 0.62, -r * 0.2)], 1.6, c=c or K.c, pitch=-lean), box(0.9, 1, r * 1.3, y=1, c=K.l, pitch=-lean)], x, z, y, rot=rot)

    def house(K, w, d, h=15):
        return [cyl(w * 0.46, 2.4, c=K.d), around(8, w * 0.34, lambda x, z, a: K.scale(w * 0.2, x, z * d / w, h * 0.32, a, K.c if int(a) % 90 else K.b)), around(5, w * 0.17, lambda x, z, a: K.scale(w * 0.15, x, z * d / w, h * 0.7, a, K.l if int(a) % 144 else K.c), 36), cyl(w * 0.1, 1, y=h * 0.8, c=K.g, e=0.6, seg=8), tor(w * 0.27, 0.9, y=h * 0.56, c=K.a)]

    def hut(K, r, h=12):
        return [cyl(r * 0.6, h * 0.6, c=K.d, seg=8), around(6, r * 0.64, lambda x, z, a: K.scale(r * 0.5, x, z, h * 0.5, a, K.b if int(a) % 120 else K.c)), sph(r * 0.22, y=h * 0.7, c=K.g, e=0.7, seg=8)]

    def base(K, r):
        return [cyl(r * 0.8, 2.6, c=K.d), around(6, r * 0.76, lambda x, z, a: K.scale(r * 0.36, x, z, 2, a, K.c if int(a) % 120 else K.b, 8))]

    def mast(K, h):
        return [cyl(2, h, c=K.b, r2=0.8, seg=8), row(3, h * 0.2, lambda y, i: tor(h * (0.17 - i * 0.04), 0.8, 0, h * 0.62 + y, 0, K.a, pitch=12, seg=9)), sph(2.2, y=h, c=K.g, e=0.9, seg=8)]

    def tank(K, r):
        return [sph(0, y=r * 0.7, c=K.b, rx=r * 0.7, ry=r * 0.7, rz=r * 0.7), around(5, r * 0.6, lambda x, z, a: K.scale(r * 0.6, x, z, r * 0.6, a, K.c, 50)), sph(r * 0.2, y=r * 1.4, c=K.g, e=0.7, seg=8)]

    def dish(K, r):
        return [cyl(r * 0.94, 1.4, c=K.a, pitch=24), cyl(r * 0.84, 0.8, y=0.9, c="#8a9ac0", e=0.08, pitch=24), sph(1.6, 0, 5, -r * 0.2, K.g, 0.8, seg=8)]

    def arm(K, l):
        return [can(1, l, c=K.a, rot=90, seg=6), both(K.scale(3.4, l * 0.42, 0, 0, 90, K.c, 0)), sph(2, c=K.l, seg=8)]

    def rim(K, r):
        return around(12, r, lambda x, z, a: K.scale(r * 0.26, x, z, 3, a, [K.c, K.b, K.l][int(a / 30) % 3], 34))

    def gun(K):
        return [cyl(5, 4, c=K.d, seg=8), both(plt([(1, -17), (4, -9), (7, 4), (1, 6)], 1.6, 0.4, 5, 0, K.c)), can(1.3, 16, 0, 5, -8, K.a, seg=8), sph(2.4, 0, 5.6, -1, K.g, 0.8, seg=8)]

    def cargo(K, s):
        return [sph(0, y=s * 0.3, c=K.b, rx=s * 0.3, ry=s * 0.3, rz=s * 0.3), tor(s * 0.38, 0.8, y=s * 0.3, c=K.a, seg=8, pitch=20)]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, 0), (-w * 0.2, -d * 0.5), (w * 0.2, -d * 0.5), (w * 0.5, 0), (w * 0.2, d * 0.5), (-w * 0.2, d * 0.5)], 1, c="#8a9ac0"), box(w * 0.9, 1.2, 1, c=K.a)]

    def lamp(K, h):
        return [cyl(3, 2, c=K.d, seg=8), beam(0, 0, 0, 2, h * 0.6, 0, 1, K.a), beam(2, h * 0.6, 0, 0, h, 0, 1, K.a), sph(2.2, y=h, c=K.g, e=1, seg=8), K.scale(3.4, 0, 0, h + 2, 0, K.c, 10)]

    def wall(K, l):
        return [row(6, l / 6, lambda x, i: K.scale(l * 0.16, x, 0, 3, 0, K.c if i % 2 else K.b, 50))]


def cr_mirrorhub(K, R):
    return [K.base(16), cyl(3, 18, c=K.b, seg=8), spinning([around(5, 14, lambda x, z, a: [cyl(7, 1.2, x, 18, z, K.a, seg=9, pitch=-10, rot=a), cyl(6, 0.8, x, 19, z, "#8a9ac0", 0.1, seg=9, pitch=-10, rot=a)]), sph(4, y=20, c=K.g, e=0.7)], 20)]


def cr_bows(K, R):   # four gold bows over a well of light
    return [cyl(22, 2.4, c=K.d), cyl(9, 1, y=2.4, c=K.g, e=0.5), row(4, 1, lambda q, i: tor(21 - i * 3, 1.3, 0, 2 + i, 0, K.a, pitch=90, rot=i * 45)), around(8, 20, lambda x, z, a: K.scale(6, x, z, 3, a, K.c if int(a) % 90 else K.l))]


def cr_scalehall(K, R):
    return [row(5, 10, lambda z, i: both(at(K.scale(19 - i * 1.6, 0, 0, 0, 90, [K.c, K.b][i % 2], 24), 12, z, 11 - i))), box(9, 9, 52, c=K.d), box(2, 1, 50, y=15, c=K.g, e=0.6), both(row(3, 17, lambda z, i: sph(1.8, 25, 4, z, K.a, seg=8)))]


def cr_thornring(K, R):
    return [tor(16, 2.4, y=5, c=K.b), around(12, 19, lambda x, z, a: horn(2.4, 14, x, 6, z, K.l if int(a) % 90 else K.a, rot=a, pitch=-18)), around(3, 16, lambda x, z, a: cyl(3, 6, x, 0, z, K.d, seg=8), 45), sph(5, y=5, c=K.c), sph(2.6, y=10, c=K.g, e=0.8, seg=8)]


# ---------------------------------------------------------------------------------------------------- the cap wood
@world
class My(Kit):
    """Sylvara's caps: shelves of bracket fungus on dead trunks, puffballs, morels like towers; the settlers live inside."""
    c, d, l, a, b, g, w = "#a07a54", "#4a3a34", "#d0b890", "#b0503c", "#6a5648", "#c8ff80", "#ffa040"
    skin = "grown"

    def shelf(K, r, x=0, z=0, y=0, rot=0, c=None):
        """A bracket: half a disc growing to -z."""
        pts = [(r * math.cos(math.radians(q)), -r * math.sin(math.radians(q)) * 0.9) for q in range(0, 181, 30)]
        return at([plt(pts, 2.4, c=c or K.c), plt([(px * 0.66, pz * 0.66) for px, pz in pts], 1.4, y=1.4, c=K.l)], x, z, y, rot=rot)

    def morel(K, r, h, x=0, z=0, c=None):
        return [cyl(r * 0.6, h * 0.4, x, 0, z, K.l, seg=8), con(r, h * 0.8, x, h * 0.7, z, c or K.b, pitch=90, r2=r * 0.2), row(3, h * 0.17, lambda y, i: tor(r * (0.8 - i * 0.2), 1.1, x, h * 0.62 + y, z, K.d, seg=9))]

    def house(K, w, d, h=15):
        return [can(w * 0.15, d * 0.96, 0, w * 0.12, 0, K.b, seg=10), row(4, d * 0.22, lambda z, i: K.shelf(w * (0.4 - i % 3 * 0.05), (w * 0.08) * (1 if i % 2 else -1), z, h * (0.4 + i % 2 * 0.16), -90 if i % 2 else 90, K.c if i != 2 else K.a)), sph(w * 0.12, w * 0.3, w * 0.08, -d * 0.36, K.l), lit(1.5, 0, w * 0.2, -d * 0.49, K.g), lit(1.3, -w * 0.26, h * 0.5, d * 0.1, K.g)]

    def hut(K, r, h=12):
        return [sph(0, y=h * 0.3, c=K.l, rx=r * 0.9, ry=h * 0.6, rz=r * 0.9), cyl(r * 0.3, 1.4, y=h * 0.86, c=K.b, seg=8), around(6, r * 0.55, lambda x, z, a: sph(r * 0.11, x, h * 0.76, z, K.a, seg=8)), lit(1.3, 0, h * 0.3, -r * 0.92, K.g)]

    def base(K, r):
        return [cyl(r, 3, c=K.b, seg=9), tor(r * 0.7, 0.8, y=3, c=K.l), tor(r * 0.4, 0.8, y=3, c=K.l), around(3, r, lambda x, z, a: horn(2, r * 0.6, x, 1.4, z, K.d, rot=a))]

    def mast(K, h):
        return [cyl(2, h * 0.9, c=K.l, r2=1.2, seg=8), con(5, 7, y=h * 0.92, c=K.a, pitch=90, r2=0.6), cyl(5, 0.6, y=h * 0.82, c=K.g, e=0.4, seg=8), K.shelf(5, 0, 0, h * 0.4, 0), K.shelf(4, 0, 0, h * 0.56, 180)]

    def tank(K, r):
        return [cyl(r * 0.5, r * 0.6, c=K.l, seg=8), sph(0, y=r * 0.9, c=K.a, rx=r, ry=r * 0.7, rz=r), around(5, r * 0.6, lambda x, z, a: sph(0, x, r * 1.44, z, K.l, rx=r * 0.14, ry=0.9, rz=r * 0.14, seg=8))]

    def dish(K, r):
        return [cyl(r * 0.4, 2, y=-2, c=K.l, r2=r, pitch=20), tor(r * 0.94, 1, c=K.b, pitch=20), sph(r * 0.2, 0, 1, 0, K.g, 0.6, seg=8)]

    def arm(K, l):
        return [can(1.6, l, c=K.b, rot=90, seg=7), row(3, l * 0.3, lambda x, i: K.shelf(4, x, 0, 0.4, 180 if i % 2 else 0, K.a if i == 1 else K.c))]

    def rim(K, r):
        return around(11, r, lambda x, z, a: K.shelf(r * 0.24, x, z, 2 + int(a) % 3, a, K.c if int(a / 32.7) % 3 else K.a))

    def gun(K):
        return [sph(0, y=4, z=3, c=K.l, rx=6, ry=5, rz=6), con(3.4, 14, 0, 5, -7, K.b, r2=2.6), cyl(4.4, 1.6, 0, 5, -14, K.a, seg=9, pitch=90), sph(2, 0, 5, -15, K.g, 0.9, seg=8), K.shelf(5, 0, 5, 8, 180)]

    def cargo(K, s):
        return [sph(s * 0.3, -s * 0.1, s * 0.24, 0, K.l, seg=8), sph(s * 0.2, s * 0.3, s * 0.16, s * 0.16, K.a, seg=8), sph(s * 0.15, s * 0.1, s * 0.12, -s * 0.36, K.c, seg=8)]

    def sheet(K, w, d):
        return [K.shelf(w * 0.5, 0, d * 0.3, 0, 0)]

    def lamp(K, h):
        return [beam(0, 0, 0, 1, h, 0, 1.4, K.l), dom(3.4, 1, h, 0, K.a, ry=3), cyl(3.4, 0.6, 1, h - 0.6, 0, K.g, 0.9, seg=8), sph(1.6, -2.4, 2, 1, K.c, seg=8)]

    def wall(K, l):
        return [can(3, l, 0, 2.4, 0, K.b, rot=90, seg=8), row(4, l * 0.22, lambda x, i: K.shelf(4, x, 0, 5, 180 if i % 2 else 0))]


def my_shelftower(K, R):
    return [cyl(8, 40, c=K.b, r2=6, seg=9), row(7, 5, lambda y, i: K.shelf(19 - i * 1.7, 0, 0, 20 + y, i * 137, [K.c, K.a, K.c][i % 3])), cyl(4, 1, y=40, c=K.d, seg=8), around(4, 15, lambda x, z, a: lit(1.4, x, 9, z, K.g), 30)]


def my_puffring(K, R):
    return [around(8, 17, lambda x, z, a: [sph(0, x, 4, z, K.l if int(a) % 90 else K.c, rx=6.4, ry=6, rz=6.4), cyl(1.6, 1, x, 9.6, z, K.d, seg=8)]), cyl(12, 1.4, c=K.d), at(K.hut(7, 11))]


def my_moreltown(K, R):
    return [K.morel(9, 34, -9, 7), K.morel(7.4, 26, 12, 9, K.c), K.morel(6.4, 21, 5, -13), K.shelf(9, -14, -11, 5, 20, K.a), cyl(23, 1.6, c=K.d, seg=9), lit(1.5, -9, 8, -2, K.g), lit(1.5, 12, 7, 1, K.g), beam(-9, 13, 7, 12, 11, 9, 1.6, K.l)]


def my_deadtrunk(K, R):   # a fallen giant, a street in it
    return [can(12, 56, 0, 8, 0, K.b, rot=12, seg=12), can(9, 57, 0, 11, 0, "#241a16", rot=12, seg=10), row(6, 9, lambda z, i: at(K.shelf(8 - i % 2 * 2, 12 if i % 2 else -12, z, 7 + i % 3, -90 if i % 2 else 90, K.c if i % 3 else K.a), rot=12)), row(4, 11, lambda z, i: at(lit(1.5, 0, 20, z, K.g), rot=12))]


# ---------------------------------------------------------------------------------------------------- the weavers under Vael
@world
class Wv(Kit):
    """The cloud weavers: everything hangs in sails and threads between three booms, bags of gas above, nothing below."""
    c, d, l, a, b, g, w = "#c08a5a", "#5a3a30", "#e0c090", "#8a5a94", "#94604a", "#ffe8b0", "#ff70a0"

    def sail(K, r, x=0, z=0, y=0, rot=0, c=None, lean=12):
        return at([plt([(0, -r), (r * 0.86, r * 0.6), (0, r * 0.3), (-r * 0.86, r * 0.6)], 1, c=c or K.c, pitch=lean, s="plain"), beam(0, 1, -r, 0, 1, r * 0.3, 0.9, K.d, pitch=lean)], x, z, y, rot=rot)

    def web(K, r, y=0, n=6, rings=2):
        return [around(n, 1, lambda x, z, a: beam(0, y, 0, x * r, y, z * r, 0.6, K.l)), [tor(r * (i + 1) / (rings + 0.6), 0.5, y=y, c=K.l, seg=n) for i in range(rings)]]

    def house(K, w, d, h=15):
        r = min(w, d) * 0.5
        return [around(3, 1, lambda x, z, a: beam(x * r * 1.05, h * 0.4, z * r * 1.05, -x * r * 0.4, h * 0.5, -z * r * 0.4, 1.8, K.d)), around(3, r * 0.52, lambda x, z, a: K.sail(r * 0.6, x, z, h * 0.6, a, [K.c, K.a, K.b][int(a) // 120]), 60), sph(0, y=h * 0.9, c=K.l, rx=r * 0.36, ry=r * 0.3, rz=r * 0.5), hul(r * 0.9, r * 0.4, 5, 0, 3, 0, K.d, shape="tear"), around(3, r, lambda x, z, a: lit(1.4, x, h * 0.4, z, K.g))]

    def hut(K, r, h=12):
        return [sph(0, y=h * 0.8, c=K.c, rx=r * 0.7, ry=r * 0.5, rz=r), hul(r * 1.1, r * 0.6, 4, 0, 2, 0, K.d, shape="tear"), both(K.sail(r * 0.7, r * 0.6, r * 0.2, h * 0.4, 130, K.a)), lit(1.2, 0, 4, -r * 0.7, K.g)]

    def base(K, r):
        return [around(3, 1, lambda x, z, a: beam(x * r, 1.6, z * r, -x * r * 0.5, 1.6, -z * r * 0.5, 2.4, K.d)), plt(ngon(3, r * 0.8, 60), 1.6, y=2.2, c=K.b), around(3, r, lambda x, z, a: sph(2.4, x, 2, z, K.l, seg=8))]

    def mast(K, h):
        return [beam(0, 0, 0, 0, h, 0, 1.4, K.d), K.sail(h * 0.26, 0, h * 0.1, h * 0.7, 0, K.c, 30), K.sail(h * 0.2, 0, h * 0.06, h * 0.44, 180, K.a, 30), sph(1.8, y=h + 1, c=K.g, e=0.8, seg=8)]

    def tank(K, r):
        return [sph(0, y=r * 0.8, c=K.c, rx=r * 0.9, ry=r * 0.7, rz=r), row(3, 1, lambda q, i: tor(r * 0.9, 0.6, 0, r * 0.8, 0, K.l, pitch=90, rot=i * 60)), hul(r, 3, 3, 0, 0, 0, K.d, shape="tear")]

    def dish(K, r):
        return [K.web(r, 0, 6, 2), plt(ngon(6, r * 0.42), 1, y=0.6, c=K.a), sph(1.5, y=2, c=K.g, e=0.8, seg=8)]

    def arm(K, l):
        return [can(0.9, l, c=K.d, rot=90, seg=6), both(K.sail(l * 0.2, l * 0.26, 0, 0.6, 90, K.c, 0))]

    def rim(K, r):
        return [around(6, r, lambda x, z, a: [cyl(0.9, 9, x, 0, z, K.d, seg=5), sph(1.6, x, 10, z, K.g if int(a) % 120 else K.a, 0.7 if int(a) % 120 else 0, seg=8)]), tor(r, 0.6, y=8, c=K.l, seg=6), tor(r, 0.6, y=4, c=K.l, seg=6)]

    def gun(K):
        return [hul(15, 7, 6, 0, 4, 1, K.b, shape="tear"), both(K.sail(7, 5, 4, 6, 140, K.c)), can(1.2, 12, 0, 4, -10, K.d, seg=8), tor(2.6, 0.7, 0, 4, -14, K.a, pitch=90, seg=8), lit(1.2, 0, 4, -15, K.g)]

    def cargo(K, s):
        return [sph(0, y=s * 0.3, c=K.b, rx=s * 0.3, ry=s * 0.26, rz=s * 0.46), row(2, s * 0.4, lambda z, i: tor(s * 0.27, 0.6, 0, s * 0.3, z, K.l, pitch=90, seg=8))]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, -d * 0.5), (0, -d * 0.3), (w * 0.5, -d * 0.5), (w * 0.3, 0), (w * 0.5, d * 0.5), (0, d * 0.3), (-w * 0.5, d * 0.5), (-w * 0.3, 0)], 0.8, c=K.c, s="plain")]

    def lamp(K, h):
        return [cyl(0.8, h, c=K.d, seg=5), K.web(4, h, 5, 1), sph(2.2, y=h, c=K.g, e=0.9, seg=8)]

    def wall(K, l):
        return [both(cyl(0.9, 9, l * 0.46, 0, 0, K.d, seg=5)), row(3, 3, lambda y, i: box(l * 0.92, 0.6, 0.6, 0, 4 + y, 0, K.l)), K.sail(l * 0.24, 0, 0, 5, 0, K.a, 70)]


def wv_greatweb(K, R):
    return [K.web(28, 12, 8, 3), around(8, 28, lambda x, z, a: [sph(3, x, 12, z, K.c if int(a) % 90 else K.a, seg=8)]), hul(20, 9, 8, 0, 14, 0, K.b, shape="tear"), sph(3, 0, 19, -3, K.g, 0.8, seg=8), around(4, 20, lambda x, z, a: beam(x, 12, z, x * 0.8, 0, z * 0.8, 0.8, K.d), 22)]


def wv_spinnery(K, R):   # a drum that takes up thread
    return [K.base(20), spinning([around(6, 13, lambda x, z, a: [K.sail(10, x, z, 16, a + 90, K.c if int(a) % 120 else K.a, 0)]), tor(8, 1, y=16, c=K.d), sph(4, y=17, c=K.g, e=0.5)], 30), beam(0, 2, 0, 0, 15, 0, 2.4, K.d)]


def wv_bagfleet(K, R):
    return [around(4, 15, lambda x, z, a: [sph(0, x, 14, z, [K.c, K.b, K.l, K.a][int(a) // 90], rx=8, ry=7, rz=12, rot=a), beam(x, 8, z, x * 0.2, 2, z * 0.2, 0.7, K.l)], 45), hul(30, 12, 6, 0, 2, 0, K.d, shape="tear"), row(3, 7, lambda z, i: lit(1.3, 0, 6, z, K.g))]


def wv_vanes(K, R):
    return [row(5, 9, lambda z, i: [box(44 - abs(i - 2) * 8, 1, 1.4, 0, 9, z, K.d), both(K.sail(8, 12 - abs(i - 2) * 2, z, 10, 90, K.c if i % 2 else K.a, 0))]), beam(0, 9, -22, 0, 9, 22, 2, K.d), sph(3, y=12, c=K.g, e=0.7, seg=8)]


# ---------------------------------------------------------------------------------------------------- the choir below
@world
class Ch(Kit):
    """The choir in the deep: ranks of pipes and mouths, ribs like a chest; it sings, so everything has an opening."""
    c, d, l, a, b, g, w = "#6a4a6a", "#2a2034", "#a888a0", "#3f8a86", "#86505a", "#a0fff0", "#ff80c0"
    skin = "grown"

    def pipe(K, r, h, x=0, z=0, c=None):
        """A pipe with an open mouth."""
        return [cyl(r * 0.7, h, x, 0, z, c or K.c, r2=r, seg=9), tor(r, 0.9, x, h, z, K.l, seg=9), cyl(r * 0.76, 0.6, x, h, z, "#140e1a", seg=9)]

    def ribs(K, w, l, h, n=4, x=0, z=0):
        return row(n, l / n, lambda q, i: tor(w / 2 * (1 - abs(i - (n - 1) / 2) * 0.12), 1.3, x, 0, q + z, K.l if i % 2 else K.b, pitch=90))

    def house(K, w, d, h=15):
        return [sph(0, z=d * 0.12, c=K.d, rx=w * 0.36, ry=h * 0.7, rz=d * 0.36), K.ribs(w * 0.86, d * 0.7, h, 4, 0, d * 0.12), row(4, w * 0.22, lambda x, i: K.pipe(w * 0.09, h * (0.6 + i % 2 * 0.3), x, -d * 0.36, K.c if i % 2 else K.b)), row(3, d * 0.16, lambda z, i: lit(1.4, 0, h * 0.72, z + d * 0.12, K.g))]

    def hut(K, r, h=13):
        return [cyl(r, h * 0.6, c=K.c, seg=9, r2=r * 0.6), tor(r * 0.6, 1.2, y=h * 0.6, c=K.l, seg=9), cyl(r * 0.44, 0.7, y=h * 0.62, c=K.g, e=0.4, seg=9), around(3, r * 0.9, lambda x, z, a: K.pipe(r * 0.26, h * 0.4, x, z, K.b), 60)]

    def base(K, r):
        return [sph(0, c=K.d, rx=r, ry=3.6, rz=r), tor(r * 0.66, 1.2, y=2.6, c=K.b), around(4, r * 0.86, lambda x, z, a: horn(1.8, r * 0.5, x, 2, z, K.l, rot=a), 45)]

    def mast(K, h):
        return [K.pipe(4, h * 0.5), cyl(1.6, h * 0.5, y=h * 0.5, c=K.b, seg=8), con(5, 9, 0, h, 0, K.c, r2=1.6, pitch=-90), tor(5, 1, y=h + 4, c=K.l, seg=9), sph(1.8, y=h + 4, c=K.g, e=0.9, seg=8)]

    def tank(K, r):
        return [sph(0, y=r * 0.6, c=K.c, rx=r * 0.9, ry=r * 0.8, rz=r * 0.9), tor(r * 0.36, 1.6, y=r * 1.3, c=K.l, seg=9), cyl(r * 0.3, 0.8, y=r * 1.28, c="#140e1a", seg=9), around(4, r * 0.86, lambda x, z, a: horn(1.4, r * 0.7, x, r * 0.5, z, K.b, rot=a + 40))]

    def dish(K, r):
        return [con(r, r * 0.8, 0, 0, 0, K.c, r2=r * 0.3, pitch=-68), tor(r, 1.2, 0, r * 0.4, -r * 0.1, K.l, pitch=22), sph(r * 0.2, c=K.g, e=0.7, seg=8)]

    def arm(K, l):
        return [can(1.8, l, c=K.b, rot=90, seg=8), row(4, l * 0.24, lambda x, i: [cyl(1.4, 3, x, 0.6, 0, K.c, r2=2, seg=8), cyl(1.4, 0.5, x, 3.6, 0, K.g if i == 1 else "#140e1a", 0.6 if i == 1 else 0, seg=8)])]

    def rim(K, r):
        return around(9, r, lambda x, z, a: K.pipe(r * 0.17, 4 + int(a / 40) % 3 * 2.4, x, z, K.c if int(a / 40) % 3 else K.b))

    def gun(K):
        return [sph(0, y=3, z=3, c=K.b, rx=6, ry=5, rz=7), con(5, 13, 0, 5, -9, K.c, r2=2, rot=180), tor(4.8, 1, 0, 5, -15.4, K.l, pitch=90, seg=9), sph(2.4, 0, 5, -14, K.g, 0.9, seg=8), row(3, 3.4, lambda x, i: cyl(1, 5, x, 6, 5, K.l, seg=6))]

    def cargo(K, s):
        return [cyl(s * 0.24, s * 0.6, -s * 0.1, 0, 0, K.b, r2=s * 0.32, seg=8), cyl(s * 0.26, 0.6, -s * 0.1, s * 0.6, 0, "#140e1a", seg=8), cyl(s * 0.16, s * 0.4, s * 0.3, 0, s * 0.14, K.c, r2=s * 0.22, seg=8)]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, 0), (-w * 0.3, -d * 0.5), (0, -d * 0.36), (w * 0.3, -d * 0.5), (w * 0.5, 0), (w * 0.2, d * 0.5), (-w * 0.2, d * 0.5)], 1.2, c=K.b), row(3, w * 0.24, lambda x, i: box(0.9, 1.6, d * 0.7, x, 0, 0, K.l))]

    def lamp(K, h):
        return [cyl(1.4, h * 0.8, c=K.b, seg=7), cyl(1.4, h * 0.3, y=h * 0.8, c=K.c, r2=3.4, seg=8), sph(2.2, y=h * 1.1, c=K.g, e=0.9, seg=8)]

    def wall(K, l):
        return [row(5, l / 5, lambda x, i: K.pipe(l * 0.09, 5 + i % 2 * 3, x, 0, K.c if i % 2 else K.b))]


def ch_organ(K, R):
    return [around(9, 20, lambda x, z, a: K.pipe(4.6, 32 - abs(int(a)) // 4, x, z + 6, [K.c, K.b, K.a][int(abs(a) / 26) % 3]), -104, 208), sph(0, z=8, c=K.d, rx=13, ry=8, rz=10), row(3, 6, lambda x, i: lit(1.6, x, 9, 6, K.g)), cyl(27, 1.6, c=K.d)]


def ch_mouth(K, R):   # lips round a dark throat, tongues of light in it
    return [sph(0, c=K.c, rx=24, ry=8, rz=20), tor(12, 3, y=6, c=K.l), cyl(11, 1, y=7, c="#140e1a"), around(7, 12, lambda x, z, a: horn(2, 9, x * 0.86, 9, z * 0.86, K.b, rot=a + 180, pitch=10)), row(3, 5, lambda x, i: sph(0, x, 8, 0, K.g, 0.5, rx=1.2, ry=0.8, rz=6 - abs(i - 1) * 2, seg=8))]


def ch_ribhall(K, R):
    return [K.ribs(50, 50, 20, 6), can(3.4, 56, 0, 23, 0, K.c, seg=9), sph(0, c=K.d, rx=17, ry=7, rz=26), both(row(3, 15, lambda z, i: K.pipe(3, 7, 9, z))), row(4, 11, lambda z, i: lit(1.5, 0, 27, z, K.g))]


def ch_echo(K, R):   # shells one behind the other, each smaller
    return [row(4, 1, lambda q, i: [con(19 - i * 4, 9, 0, 9 + i * 3, 12 - i * 9, [K.c, K.b, K.a, K.l][i], r2=9 - i * 2, pitch=24), tor(19 - i * 4, 1.1, 0, 7.6 + i * 3, 16 - i * 9, K.l, pitch=114)]), sph(3.4, 0, 19, -18, K.g, 0.8), sph(0, c=K.d, rx=20, ry=4, rz=20)]


# ---------------------------------------------------------------------------------------------------- the polar stations
@world
class Pl(Kit):
    """Northwatch: orange cabins on skis, coupled like trains, guyed masts, snow fences; it can all be towed away."""
    c, d, l, a, b, g, w = "#b0562c", "#34424c", "#a8b8c0", "#d0a83c", "#5f7480", "#ffe0a0", "#ff4040"

    def cabin(K, w, d, h=8, x=0, z=0, rot=0, c=None):
        """A cabin on two skis, rounded windows along its ridge."""
        return at([both(box(1.8, 1.2, d * 1.2, w * 0.36, 0, -d * 0.03, K.d)), box(w, h * 0.8, d, y=2, c=c or K.c, t=0.14), box(w * 0.6, 1, d * 0.8, y=2 + h * 0.8, c=K.l), box(w * 0.5, 0.7, d * 0.12, y=3 + h * 0.8, z=-d * 0.24, c=K.g, e=0.5)], x, z, rot=rot)

    def house(K, w, d, h=12):
        return [K.cabin(w * 0.36, d * 0.9, h * 0.8, -w * 0.28, 0), K.cabin(w * 0.36, d * 0.56, h * 0.7, w * 0.26, d * 0.16, 0, K.b), can(3, w * 0.3, 0, 6, d * 0.14, K.l, rot=90, seg=8), K.cabin(w * 0.3, d * 0.28, h * 0.5, w * 0.24, -d * 0.3, 90), beam(-w * 0.06, 0, -d * 0.34, -w * 0.06, h + 8, -d * 0.34, 1.2, K.d), lit(1.3, -w * 0.06, h + 9, -d * 0.34, K.w)]

    def hut(K, r, h=10):
        return [K.cabin(r * 1.2, r * 1.9, h * 0.8), box(1, h, 1, r * 0.4, h * 0.6, r * 0.5, K.d), lit(1, r * 0.4, h * 1.6 + 1, r * 0.5, K.w)]

    def base(K, r):
        return [both(box(r * 0.24, 2, r * 2.1, r * 0.7, 0, 0, K.d)), row(3, r * 0.6, lambda z, i: box(r * 1.7, 1.2, r * 0.46, 0, 1.8, z, K.b if i % 2 else K.l))]

    def mast(K, h):
        return [box(1.4, h, 1.4, c=K.c), box(1.6, h * 0.2, 1.6, y=h * 0.4, c=K.l), box(1.6, h * 0.2, 1.6, y=h * 0.8, c=K.l), around(3, 1, lambda x, z, a: beam(x * h * 0.32, 0, z * h * 0.32, 0, h * 0.86, 0, 0.6, K.d)), K.top(h + 1)]

    def tank(K, r):
        return [both(box(1.8, 1.4, r * 2.1, r * 0.4, 0, 0, K.d)), can(r * 0.64, r * 1.8, 0, r * 0.76, 0, K.a, seg=10), row(2, r, lambda z, i: can(r * 0.68, 1.4, 0, r * 0.76, z, K.d, seg=10)), cyl(r * 0.2, 2, y=r * 1.36, c=K.l, seg=8)]

    def dish(K, r):
        return [sph(0, y=0, c=K.l, rx=r * 0.8, ry=r * 0.7, rz=r * 0.8), tor(r * 0.8, 0.8, y=0, c=K.c), box(r * 1.5, 0.8, 0.8, y=r * 0.66, c=K.b)]

    def arm(K, l):
        return [box(l, 1.4, 1.4, c=K.c), row(3, l * 0.34, lambda x, i: cyl(1.8, 3, x, 0.4, 0, K.l if i % 2 else K.b, seg=8))]

    def rim(K, r):   # snow fences
        return around(6, r, lambda x, z, a: [box(r * 0.7, 1, 1, x, 5, z, K.c, rot=a), box(r * 0.7, 1, 1, x, 2.6, z, K.c, rot=a), box(1, 7, 1, x * 1.02, 0, z * 1.02, K.d, rot=a)])

    def gun(K):
        return [both(box(2, 2, 14, 4.6, 0, 1, K.d)), box(9, 5, 9, y=2, z=2, c=K.c, t=0.2), tube(1.5, 16, 0, 5, -9, K.b), box(5, 1.4, 5, y=7, z=2, c=K.l), lit(1, 2, 9, 3, K.w)]

    def cargo(K, s):
        return [both(box(1, 1, s * 1.1, s * 0.24, 0, 0, K.d)), box(s * 0.6, s * 0.34, s * 0.8, y=1, c=K.b), box(s * 0.62, 0.8, s * 0.16, y=s * 0.34 + 1, z=-s * 0.2, c=K.a), box(s * 0.62, 0.8, s * 0.16, y=s * 0.34 + 1, z=s * 0.2, c=K.a)]

    def sheet(K, w, d):
        return [box(w, 0.8, d, c="#3a5068", e=0.05), row(3, d * 0.36, lambda z, i: box(w * 1.04, 1, 0.8, 0, 0.2, z, K.l))]

    def lamp(K, h):
        return [box(1.2, h, 1.2, c=K.c), box(1.3, h * 0.3, 1.3, y=h * 0.35, c=K.l), cyl(2.6, 2.6, y=h, c=K.g, e=0.9, seg=8), cyl(3, 1, y=h + 2.6, c=K.d, seg=8)]

    def wall(K, l):
        return [row(3, 2.4, lambda y, i: box(l, 1, 1, 0, 2.6 + y, 0, K.c if i % 2 else K.b)), row(4, l * 0.3, lambda x, i: beam(x, 0, 3, x, 7, 0, 1, K.d))]


def pl_sledgetrain(K, R):
    return [K.cabin(12, 19, 9, -4, -17, 14), K.cabin(11, 15, 7, 1, 2, 4, K.b), K.cabin(11, 15, 7, 0, 19, -8, K.a), beam(-2, 3, -7, 0, 3, -5, 1.4, K.d), beam(1, 3, 10, 1, 3, 11, 1.4, K.d), lit(1.5, -7, 8, -27, K.g)]


def pl_domecamp(K, R):
    return [dom(15, 0, 0, 3, K.l, ry=11), around(3, 0.01, lambda x, z, a: tor(15.2, 0.8, 0, 0, 3, K.c, pitch=90, rot=a / 2)), around(4, 21, lambda x, z, a: K.cabin(8, 12, 6, x, z + 2, a, K.c if int(a) % 180 else K.b), 45), can(3, 9, 0, 3, -14, K.b, seg=8), lit(1.6, 0, 12, 3, K.g)]


def pl_radome(K, R):
    return [around(6, 17, lambda x, z, a: beam(x, 0, z, x * 0.5, 14, z * 0.5, 1.4, K.d)), cyl(13, 2, y=13, c=K.b, seg=9), sph(11, y=22, c=K.l), tor(11.2, 0.7, y=22, c=K.c), tor(11.2, 0.7, y=22, c=K.c, pitch=90, rot=40), K.cabin(9, 12, 6, 15, 13, 40), K.top(34)]


def pl_drillrig(K, R):
    return [K.cabin(26, 20, 8, 0, 8, 90, K.b), both(beam(9, 0, -18, 2, 36, -10, 1.8, K.c)), beam(0, 0, 2, 0, 36, -9, 1.8, K.c), box(7, 5, 7, y=33, z=-10, c=K.d), cyl(1.8, 32, z=-10, c=K.l, seg=8), cyl(6, 2, z=-10, c=K.a, seg=8), sph(0, 0, 0, -21, "#c8d8e0", rx=9, ry=3, rz=6), K.top(40, 1.4, z=-10)]


def pl_flagline(K, R):
    return [row(4, 6, lambda x, i: [cyl(0.8, 9 + i % 2, x, 0, i % 2 * 3 - 1.5, K.d, seg=5), box(4, 0.6, 2.6, x + 2, 8 + i % 2, i % 2 * 3 - 1.5, K.c if i % 2 else K.a, roll=8, s="plain")])]
