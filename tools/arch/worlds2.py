"""Part two's worlds: the Rim's relays, Hesperos by day, dusk and night, the brown dwarf's bands, the Underforge, the black
glass, the archive moon and its garden, Nadir's core; the ash ring, Hesperos' pole, the cinder moons, Kalliope by night, the
gate harbour and the auditors' court."""
from kit import *


@world
class Ri(Kit):
    """The Rim: listening posts of hexagonal cells joined like a comb, frost on every other lid."""
    c, d, l, a, b, g, w = "#4c586e", "#252d3c", "#8794aa", "#d8702c", "#3c5468", "#60e8ff", "#ff5040"

    def cell(K, r, h, x, z, c, lid=None):
        return [cyl(r, h, x, 0, z, c, seg=6, rot=30, r2=r * 0.94), cyl(r * 0.66, 1, x, h, z, lid, seg=6, rot=30) if lid else None]

    def house(K, w, d, h=12):
        r = min(w * 0.29, d * 0.31)
        q = r * 1.76
        return [K.cell(r, h, -q / 2, -r * 0.76, K.c, K.l), K.cell(r, h * 0.7, q / 2, -r * 0.76, K.b, K.d), K.cell(r, h * 1.4, 0, r * 0.78, K.c, K.d), K.cell(r * 0.98, h * 0.5, -q, r * 0.78, K.d, K.l) if w > d else K.cell(r * 0.98, h * 0.5, q / 2, r * 2.3, K.d, K.l),
                lit(1.3, q / 2, h * 0.7 + 1.6, -r * 0.76, c=K.g), lit(1, 0, h * 1.4 + 1.6, r * 0.78, c=K.g)]

    def hut(K, r, h=12):
        return [K.cell(r * 0.9, h * 0.6, 0, 0, K.c), K.cell(r * 0.5, h, r * 0.3, r * 0.3, K.l, K.d), lit(1, 0, h * 0.7, -r * 0.5, c=K.g)]

    def base(K, r):
        return [cyl(r, 2, c=K.d, seg=6, rot=30), cyl(r * 0.78, 3, c=K.b, seg=6, rot=30), around(3, r * 0.94, lambda x, z, a: cyl(r * 0.16, 3.6, x, 0, z, K.l, seg=6), 60)]

    def mast(K, h):
        return [around(3, h * 0.24, lambda x, z, a: beam(x, 0, z, x * 0.1, h * 0.62, z * 0.1, 1.1, K.l)), cyl(1, h * 0.6, y=h * 0.4, c=K.c, seg=6), cyl(h * 0.1, 1, y=h * 0.62, c=K.a, seg=6), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r, r * 1.2, c=K.l, seg=6, rot=30), cyl(r * 1.08, 2, y=r * 0.5, c=K.d, seg=6, rot=30), cyl(r * 0.6, r * 0.3, y=r * 1.2, c=K.b, seg=6, rot=30), box(r * 0.3, 1.4, r * 1.1, y=r * 1.2, c=K.a)]

    def dish(K, r):
        q = r * 0.5
        return [at([cyl(q, 1.2, 0, -0.6, 0, K.l, seg=6, rot=30)] + around(3, q * 1.72, lambda x, z, a: cyl(q, 1.2, x, -0.6 - z * 0.3, z, K.l if a else K.c, seg=6, rot=30, pitch=17), 0), z=q * 0.2),
                around(3, q * 1.72, lambda x, z, a: cyl(q, 1.2, x, -0.6 - z * 0.3, z, K.c, seg=6, rot=30, pitch=17), 60), lit(1.2, y=q * 1.4, c=K.g)]

    def arm(K, l):
        return [box(l, 1.8, 1.8, y=-0.9, c=K.l), row(3, l * 0.4, lambda x, i: cyl(2.6, 1.8, x, -0.9, 0, K.c, seg=6))]

    def rim(K, r):
        return around(6, r, lambda x, z, a: cyl(r * 0.2, 4, x, 0, z, K.b if int(a) % 120 else K.l, seg=6, rot=30), 30)

    def gun(K):
        return [cyl(6.4, 5, c=K.c, seg=6, rot=30), cyl(4, 2, y=5, c=K.l, seg=6, rot=30), box(1.6, 2, 15, 2.2, 2, -8, K.d, m=1), box(1.4, 0.8, 12, y=3, z=-7, c=K.g, e=0.7), lit(0.9, y=7.6, z=2, c=K.w)]

    def cargo(K, s):
        return [cyl(s * 0.44, s * 0.6, c=K.a, seg=6), cyl(s * 0.3, s * 0.1, y=s * 0.6, c=K.l, seg=6)]

    def sheet(K, w, d):
        return [plt(ngon(6, w * 0.5, 90, d * 0.58), 0.8, c=K.b, e=0.08), box(w * 0.9, 1, 0.8, y=-0.3, c=K.l), lit(0.8, y=0.6, c=K.g)]

    def lamp(K, h):
        return [cyl(3.6, 2, c=K.d, seg=6), cyl(0.8, h, c=K.l, seg=6), cyl(2.6, 1, y=h, c=K.l, seg=6), lit(1.5, y=h + 1.6, c=K.g)]

    def wall(K, l):
        return row(4, l / 4, lambda x, i: cyl(l * 0.14, 4 + i % 2, x, 0, 0, K.l if i % 2 else K.b, seg=6, rot=30))


@world
class Hc(Kit):
    """Hesperos at dusk: terraces under rows of barrel vaults, arcades, warm windows."""
    c, d, l, a, b, g, w = "#8a6446", "#432f24", "#b08c64", "#5f7f86", "#a2583c", "#ffb060", "#ff6040"

    def house(K, w, d, h=14):
        n = max(2, int(round(w / 13.0)))
        r = w / n / 2
        return [box(w, h * 0.55, d, c=K.d), row(n, 2 * r, lambda x, i: can(r * 0.92, d * 0.74, x, h * 0.55, d * 0.1, K.b if i % 2 else K.c)), box(w * 0.98, 1, d * 0.17, y=h * 0.55, z=-d * 0.39, c=K.l),
                row(n, 2 * r, lambda x, i: box(r * 0.8, r * 0.6, 0.8, x, h * 0.55, -d * 0.29, K.g, 0.9))]

    def hut(K, r, h=12):
        return [box(r * 1.7, h * 0.5, r * 1.6, c=K.l), can(r * 0.7, r * 1.5, y=h * 0.5, c=K.b), box(r * 0.6, 3, 0.8, y=h * 0.5, z=-r * 0.8, c=K.g, e=0.9), box(r * 0.3, h * 0.9, r * 0.3, r * 0.6, 0, r * 0.7, K.d)]

    def base(K, r):
        return [cyl(r, 1.6, c=K.b, seg=8, rot=22.5), cyl(r * 0.8, 2.6, c=K.l, seg=8, rot=22.5), cyl(r * 0.6, 3.2, c=K.c, seg=8, rot=22.5)]

    def mast(K, h):
        return [box(6, h * 0.5, 6, c=K.b, t=0.3), box(3.6, h * 0.4, 3.6, y=h * 0.5, c=K.l), can(2.6, 5, y=h * 0.9, c=K.a, rot=90, seg=10), box(8, 1.2, 8, y=h * 0.48, c=K.d), K.top(h + 1.6)]

    def tank(K, r):
        return [con(r, r * 0.9, y=r * 0.45, c=K.b, pitch=-90, r2=r * 0.5), cyl(r, r * 0.4, y=r * 0.9, c=K.l), con(r * 0.96, r * 0.7, y=r * 1.65, c=K.a, pitch=90, r2=r * 0.2)]

    def dish(K, r):
        return [cyl(r, 1.4, y=-0.7, c=K.b, pitch=34), cyl(r * 0.8, 1.8, y=-0.7, c=K.l, pitch=34), cyl(r * 0.3, 2.4, y=-0.7, c=K.a, pitch=34), beam(0, -r * 0.4, r * 0.4, 0, r * 0.6, -r * 0.5, 1.2, K.d), lit(1.1, y=r * 0.6, z=-r * 0.5, c=K.g)]

    def arm(K, l):
        return [box(l, 2, 2.6, y=-1, c=K.b), row(4, l / 4, lambda x, i: can(1.2, 3.4, x, -1.4, 0, K.d, seg=8)), can(1.8, 4, l * 0.44, 0.6, 0, K.l, rot=90, seg=10)]

    def rim(K, r):
        return around(12, r, lambda x, z, a: can(r * 0.22, 3.4, x, 1.4, z, K.l if int(a) % 60 else K.b, rot=a, seg=10))

    def gun(K):
        return [can(4.6, 12, y=3, c=K.c, seg=12), box(12, 3, 5, y=0, z=3, c=K.b), tube(1.7, 14, 2.4, 3.6, -10, K.d, m=1), box(2, 1, 6, y=7, c=K.a), lit(0.9, y=8.2, z=4, c=K.w)]

    def cargo(K, s):
        return [cyl(s * 0.26, s * 0.4, c=K.b, r2=s * 0.42), con(s * 0.4, s * 0.3, y=s * 0.54, c=K.l, pitch=90, r2=s * 0.16)]

    def sheet(K, w, d):
        return [row(3, w / 3, lambda x, i: can(w * 0.17, d, x, -w * 0.12, 0, [K.a, K.l, K.a][i], s="plain")), box(w, 1, 1, y=0, z=-d * 0.48, c=K.d)]

    def lamp(K, h):
        return [box(4, h * 0.4, 4, c=K.b), cyl(0.9, h * 0.6, y=h * 0.4, c=K.d, seg=6), can(1.7, 6, y=h, c=K.g, e=1, rot=90, seg=8), box(7.4, 0.8, 2, y=h + 1.6, c=K.d)]

    def wall(K, l):
        return [box(l, 3.4, 4, c=K.l), row(5, l / 5, lambda x, i: can(l * 0.09, 4.4, x, 3.4, 0, K.b, seg=8))]


@world
class Hd(Kit):
    """Hesperos by day: low houses sunk under wide slatted shades, everything white-hot kept off."""
    c, d, l, a, b, g, w = "#7c5a40", "#36241a", "#b4926a", "#d86a34", "#5e4636", "#ffd080", "#ff5040"

    def house(K, w, d, h=14):
        n = max(5, int(round(d / 6.0)))
        s = d / n
        return [box(w * 0.7, h * 0.5, d * 0.76, c=K.b), box(w * 0.4, h * 0.2, d * 0.3, y=h * 0.5, z=d * 0.12, c=K.a), both(box(1.8, h * 0.9, d, w * 0.42, 0, 0, K.d)),
                row(n, s, lambda z, i: box(w, 0.8, s * 0.56, 0, h * 0.9, z, K.l if i % 2 else K.c, pitch=14)), lit(1.1, -w * 0.3, h * 0.5, -d * 0.46, c=K.g)]

    def hut(K, r, h=10):
        return [cyl(r * 0.8, h * 0.4, c=K.b), row(4, r * 0.46, lambda z, i: box(r * 1.9, 0.8, r * 0.26, 0, h * 0.8, z, K.l if i % 2 else K.c)), both(box(1.4, h * 0.8, r * 1.7, r * 0.8, 0, 0, K.d))]

    def base(K, r):
        return [box(r * 1.8, 1.6, r * 1.4, c=K.d), row(5, r * 0.36, lambda x, i: box(r * 0.2, 1.6, r * 1.7, x, 1.4, 0, K.c if i % 2 else K.l))]

    def mast(K, h):
        return [box(2.4, h, 2.4, c=K.d), row(4, h * 0.13, lambda y, i: box(h * 0.34 - i * 1.6, 0.9, 5 - i * 0.8, 0, h * 0.7 + y, 0, K.l if i % 2 else K.a, roll=0)), box(8, 1.6, 8, c=K.b), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 0.76, r * 1.1, c=K.a), around(8, r * 0.76, lambda x, z, a: box(1.2, r * 1.2, r * 0.5, x, 0, z, K.l, rot=a)), cyl(r * 0.36, r * 0.24, y=r * 1.1, c=K.d)]

    def dish(K, r):
        return [row(5, r * 0.38, lambda z, i: box(r * (1.9 - 0.5 * abs(i - 2)), 0.9, r * 0.24, 0, -0.4 + (i - 2) ** 2 * 0.8, z, K.l, pitch=(i - 2) * -14)), both(box(1.2, 1.2, r * 1.7, r * 0.5, -1.2, 0, K.d)), lit(1.2, y=r * 0.5, c=K.w)]

    def arm(K, l):
        return [box(l, 1, 1, y=-0.5, z=-2, c=K.d), box(l, 1, 1, y=-0.5, z=2, c=K.d), row(7, l / 7, lambda x, i: box(l * 0.07, 0.8, 6, x, 0.5, 0, K.l))]

    def rim(K, r):
        return [both(box(1.2, 6, r * 1.8, r, 0, 0, K.d)), row(3, r * 0.6, lambda z, i: both(box(4, 0.8, r * 0.36, r, 6, z, K.l)))]

    def gun(K):
        return [box(10, 4, 10, c=K.b, t=0.2), row(3, 3.4, lambda z, i: box(13, 0.9, 1.8, 0, 6.6, z + 1.4, K.l)), tube(2.2, 14, 0, 3.4, -9, K.d), both(box(1, 6, 9, 5.6, 0.6, 1, K.a)), lit(0.9, y=8, z=6, c=K.w)]

    def cargo(K, s):
        return [box(s * 0.7, s * 0.4, s * 0.8, c=K.b), row(3, s * 0.28, lambda z, i: box(s * 0.84, s * 0.12, s * 0.16, 0, s * 0.42, z, K.l))]

    def sheet(K, w, d):
        return [row(4, d / 4, lambda z, i: box(w, 0.7, d * 0.17, 0, -0.3, z, K.l if i % 2 else K.c)), both(box(1, 1.2, d, w * 0.42, -0.9, 0, K.d))]

    def lamp(K, h):
        return [box(3, h, 1.6, c=K.d), row(3, 2.6, lambda z, i: box(7, 0.8, 1.4, 0, h, z, K.l)), lit(1.5, y=h - 1.4, z=-4, c=K.g), box(5, 1.6, 5, c=K.b)]

    def wall(K, l):
        return [box(l, 1.6, 4.4, c=K.d), row(6, l / 6, lambda x, i: box(l * 0.08, 5, 3.4, x, 1, 0, K.l if i % 2 else K.a, roll=18))]


@world
class Hn(Kit):
    """Hesperos by night: round towers under steep cones, a ring of lamplight below the eaves."""
    c, d, l, a, b, g, w = "#56617a", "#2a3140", "#8b98ae", "#b8863c", "#3c4a66", "#ffb060", "#ff6040"

    def tower(K, r, h, x, z, roof=None):
        return [cyl(r * 0.8, h, x, 0, z, K.l, seg=10), cyl(r * 0.96, 0.9, x, h - 0.9, z, K.g, 0.7), cyl(r * 0.88, r * 1.1, x, h, z, roof or K.b, r2=r * 0.08, seg=10)]

    def house(K, w, d, h=16):
        r = min(w, d) * 0.36
        return [K.tower(r, h, -w * 0.14, d * 0.04), K.tower(r * 0.62, h * 1.3, w * 0.5 - r * 0.62, -d * 0.5 + r * 0.7, K.c), box(w * 0.5, h * 0.5, r * 0.8, w * 0.12, 0, d * 0.5 - r * 0.42, K.c), box(w * 0.52, 1, 1.6, w * 0.12, h * 0.5, d * 0.5 - r * 0.42, K.a),
                lit(1.2, -w * 0.14, h + r * 1.2, d * 0.04, c=K.w)]

    def hut(K, r, h=10):
        return [K.tower(r, h * 0.7, 0, 0), box(r * 0.7, h * 0.4, r * 0.8, z=-r * 0.9, c=K.c), lit(0.9, z=-r * 1.3, y=h * 0.3, c=K.g)]

    def base(K, r):
        return [cyl(r, 1.4, c=K.d), cyl(r * 0.84, 2.4, c=K.c), cyl(r * 0.66, 3.2, c=K.d), tor(r * 0.75, 0.5, y=2.5, c=K.g, e=0.6)]

    def mast(K, h):
        return [cyl(h * 0.12, h * 0.5, c=K.c, r2=h * 0.07), cyl(h * 0.12, h * 0.1, y=h * 0.5, c=K.b, r2=h * 0.02, seg=10), cyl(1, h * 0.5, y=h * 0.5, c=K.a, seg=6), tor(h * 0.1, 0.6, y=h * 0.78, c=K.l), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r * 0.7, r * 0.5, c=K.d), sph(0, y=r * 1.1, c=K.l, rx=r, ry=r * 0.8), cyl(r * 0.5, r * 0.9, y=r * 1.7, c=K.b, r2=r * 0.06, seg=10), tor(r, 0.7, y=r * 1.1, c=K.a)]

    def dish(K, r):
        return [con(r, r * 0.8, y=0, c=K.b, pitch=-52, r2=r * 0.16), cyl(r * 0.84, 0.8, y=r * 0.18, z=-r * 0.24, c=K.l, pitch=38), lit(1.6, y=r * 0.36, z=-r * 0.4, c=K.g)]

    def arm(K, l):
        return [con(1.9, l, c=K.l, rot=90, r2=0.8), can(2.8, 3, -l * 0.44, 0, 0, K.a, rot=90, seg=10), sph(1.8, l * 0.48, 0, 0, K.g, 1)]

    def rim(K, r):
        return around(8, r, lambda x, z, a: [cyl(2, 4, x, 0, z, K.c, seg=8), cyl(2.6, 2.4, x, 4, z, K.b, r2=0.3, seg=8)], 22)

    def gun(K):
        return [cyl(6, 5, c=K.c), cyl(6.4, 4, y=5, z=1, c=K.b, r2=0.8), con(2.6, 14, 0, 3.4, -9, K.l, r2=1.3), sph(1.5, z=-16, y=3.4, c=K.g, e=0.9), lit(0.9, y=9.6, z=1, c=K.w)]

    def cargo(K, s):
        return [cyl(s * 0.34, s * 0.5, c=K.l, seg=10), cyl(s * 0.4, s * 0.3, y=s * 0.5, c=K.a, r2=s * 0.06, seg=10)]

    def sheet(K, w, d):
        return [plt(ngon(10, w * 0.5, 0, d * 0.5), 0.7, c=K.b, s="plain"), around(5, w * 0.2, lambda x, z, a: box(0.8, 0.9, w * 0.34, x, -0.2, z * d / w, K.l, rot=a))]

    def lamp(K, h):
        return [cyl(3, 1.6, c=K.d), cyl(0.9, h * 0.8, c=K.c, seg=6), cyl(1.7, 2.6, y=h * 0.8, c=K.g, e=1, seg=8), cyl(2.8, 2.4, y=h * 0.8 + 2.6, c=K.b, r2=0.3, seg=8)]

    def wall(K, l):
        return [box(l, 3, 2.4, c=K.c), row(3, l * 0.42, lambda x, i: cyl(2.8, 5, x, 0, 0, K.l, r2=1.6, seg=8)), box(l * 0.9, 0.6, 0.8, y=3, c=K.a)]


@world
class Dw(Kit):
    """The brown dwarf's bands: hulls like drops, nose to the storm, moored on cables with a vane behind."""
    c, d, l, a, b, g, w = "#6e4436", "#341f1a", "#a4745a", "#e0783c", "#54342c", "#ff7a4a", "#ffd060"

    def house(K, w, d, h=14):
        return [hul(d, w * 0.62, h * 1.3, y=5, c=K.c, shape="tear"), hul(d * 0.56, w * 0.26, h * 0.7, y=h * 0.7 + 1, z=-d * 0.08, c=K.l, shape="tear"), box(1.4, h * 0.7, d * 0.3, y=5, z=d * 0.36, c=K.a),
                box(w * 0.5, 1.2, d * 0.13, y=4, z=d * 0.42, c=K.a), both(beam(w * 0.2, 6, -d * 0.12, w * 0.5, 0, -d * 0.3, 0.9, K.d)), both(box(4, 2, 4, w * 0.48, 0, -d * 0.31, K.b)), lit(1.2, y=h * 0.75, z=-d * 0.42, c=K.g)]

    def hut(K, r, h=10):
        return [hul(r * 2.1, r * 1.3, h * 1.2, y=3, c=K.l, shape="tear"), box(1.2, h * 0.7, r * 0.7, y=3, z=r * 0.7, c=K.a), box(r * 1.9, 1.4, r * 0.5, z=-r * 0.3, c=K.d)]

    def base(K, r):
        return [both(hul(r * 1.9, r * 0.36, 4, r * 0.56, 1, 0, K.b, shape="tear")), box(r * 1.3, 1.6, r * 0.9, y=1.4, z=-r * 0.1, c=K.c), box(r * 1.4, 1, 1.4, y=2, z=r * 0.6, c=K.a)]

    def mast(K, h):
        return [fin(h, h * 0.3, h * 0.12, c=K.c, sweep=h * 0.2, t=2), both(beam(1, h * 0.5, 2, h * 0.3, 0, -2, 0.7, K.l)), box(h * 0.26, 1, h * 0.12, y=h * 0.9, z=h * 0.12, c=K.a), K.top(h + 0.6, z=h * 0.14)]

    def tank(K, r):
        return [hul(r * 2.5, r * 1.5, r * 1.6, y=r * 0.7, c=K.l, shape="tear"), both(box(r * 0.7, 1, r * 0.6, r * 0.7, r * 0.6, r * 0.7, K.a)), box(1.2, r * 0.8, r * 0.6, y=r * 0.8, z=r * 0.8, c=K.a), can(r * 0.72, 1.4, y=r * 0.7, z=-r * 0.3, c=K.b)]

    def dish(K, r):
        return [plt([(0, -r), (r * 0.7, -r * 0.4), (r * 0.8, r * 0.3), (0, r), (-r * 0.8, r * 0.3), (-r * 0.7, -r * 0.4)], 1.2, c=K.l, pitch=30), hul(r * 1.6, r * 0.4, 3, y=0.6, c=K.a, shape="tear", pitch=30), lit(1.2, y=r * 0.55, z=-r * 0.6, c=K.w)]

    def arm(K, l):
        return [hul(l, 2.8, 2.4, c=K.b, shape="tear", rot=-90), box(1, 1, 6, -l * 0.42, 0, 0, K.a)]

    def rim(K, r):
        return around(6, r, lambda x, z, a: hul(8, 3.4, 4, x, 2, z, K.b, shape="tear"), 30)

    def gun(K):
        return [hul(17, 9, 9, y=3.4, z=1, c=K.c, shape="tear"), con(2, 12, 0, 3.8, -10, K.l, r2=1.2), both(con(1.3, 11, 4.6, 3, -7, K.d, r2=0.9)), box(1.2, 4, 5, y=5, z=6, c=K.a), lit(0.9, y=8, c=K.w)]

    def cargo(K, s):
        return [hul(s * 1.1, s * 0.56, s * 0.6, y=s * 0.2, c=K.a, shape="tear"), box(s * 0.7, s * 0.14, s * 0.16, c=K.d)]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, d * 0.5), (-w * 0.2, -d * 0.5), (w * 0.2, -d * 0.5), (w * 0.5, d * 0.5), (0, d * 0.2)], 0.7, c=K.a, s="plain"), box(w * 0.5, 0.9, 1, y=-0.3, z=-d * 0.44, c=K.l)]

    def lamp(K, h):
        return [fin(h, 5, 2, c=K.b, sweep=3, t=1.6), hul(8, 3, 3, y=h, z=1, c=K.l, shape="tear"), lit(1.5, y=h, z=-3.6, c=K.g)]

    def wall(K, l):
        return row(3, l / 3, lambda x, i: hul(9, l * 0.24, 5, x, 1.4, 0, K.b if i % 2 else K.l, shape="tear"))


@world
class Fg(Kit):
    """The Underforge: works like cogwheels, teeth of black iron round a pit that glows."""
    c, d, l, a, b, g, w = "#4e3a33", "#221714", "#77584a", "#a87a2c", "#6a2a20", "#ff5a20", "#ff3a20"

    def cog(K, r, h, x=0, z=0, n=8, c=None):
        return at([cyl(r * 0.8, h, c=c or K.c), around(n, r * 0.84, lambda X, Z, a: box(r * 0.3, h * 0.86, r * 0.3, X, 0, Z, K.l if c else K.d, rot=a, t=0.12)), cyl(r * 0.5, 0.8, y=h, c=K.d), tor(r * 0.42, 0.9, y=h + 0.8, c=K.g, e=0.7)], x, z)

    def house(K, w, d, h=14):
        r = min(w, d) * 0.5
        s = abs(w - d) * 0.5 + r * 0.3
        e = (1, 0) if w >= d else (0, 1)
        return [K.cog(r, h, -e[0] * (w / 2 - r), -e[1] * (d / 2 - r), 8, K.c), cyl(s, h * 0.6, e[0] * (w / 2 - s), 0, e[1] * (d / 2 - s) + (r - s) * e[0], K.b, seg=9), cyl(s * 0.5, h * 1.1, e[0] * (w / 2 - s), 0, e[1] * (d / 2 - s) + (r - s) * e[0], K.d),
                cyl(s * 0.3, 0.8, e[0] * (w / 2 - s), h * 1.1, e[1] * (d / 2 - s) + (r - s) * e[0], K.g, 0.9)]

    def hut(K, r, h=10):
        return [cyl(r * 0.76, h * 0.8, c=K.b, seg=9), around(6, r * 0.8, lambda x, z, a: box(r * 0.3, h * 0.6, r * 0.34, x, 0, z, K.d, rot=a)), cyl(r * 0.3, 0.8, y=h * 0.8, c=K.g, e=0.9)]

    def base(K, r):
        return [plt(star(10, r, r * 0.82), 3, y=1.5, c=K.d), cyl(r * 0.66, 3.2, c=K.c, seg=9)]

    def mast(K, h):
        return [around(4, h * 0.13, lambda x, z, a: box(2.4, h * 0.5, 5, x, 0, z, K.d, rot=a, t=0.4), 45), cyl(2.4, h * 0.94, c=K.l, r2=1.2, seg=8), cyl(h * 0.13, 2, y=h * 0.7, c=K.b, seg=9), cyl(1.8, 1.4, y=h * 0.94, c=K.g, e=1, seg=8)]

    def tank(K, r):
        return [cyl(r * 0.6, r * 1.1, c=K.l, r2=r), cyl(r * 0.84, 0.8, y=r * 1.1, c=mix(K.g, K.d, 0.55), e=0.4), cyl(r * 0.3, 1.2, y=r * 1.1, c=K.g, e=0.8, seg=9), around(4, r * 0.8, lambda x, z, a: box(r * 0.24, r * 1.2, r * 0.5, x, 0, z, K.d, rot=a, t=0.1), 45)]

    def dish(K, r):
        return [plt(star(9, r, r * 0.8), 1.6, c=K.l, pitch=30), cyl(r * 0.6, 2.4, y=-0.4, c=K.d, pitch=30), sph(r * 0.2, y=r * 0.2, c=K.g, e=0.9)]

    def arm(K, l):
        return [box(l, 3, 2, y=-1.5, c=K.l), cyl(3.4, 3.6, -l * 0.4, -1.8, 0, K.b, seg=8), cyl(2.4, 3.6, l * 0.42, -1.8, 0, K.d, seg=8), box(l * 0.6, 0.8, 0.8, y=1.5, c=K.a)]

    def rim(K, r):
        return around(9, r, lambda x, z, a: box(r * 0.28, 5, r * 0.22, x, 0, z, K.d if int(a) % 80 else K.b, rot=a, t=0.2))

    def gun(K):
        return [cyl(5.4, 6, c=K.c, seg=9), around(5, 5.6, lambda x, z, a: box(2.6, 4, 2.4, x, 1, z, K.d, rot=a), 36), tube(2.6, 13, 0, 4, -10, K.l), cyl(3, 0.8, y=6, c=K.g, e=0.8, seg=9), box(2, 2, 6, 5, 4, -5, K.a, m=1)]

    def cargo(K, s):
        return [plt(star(6, s * 0.5, s * 0.36), s * 0.36, y=s * 0.2, c=K.l), cyl(s * 0.2, s * 0.1, y=s * 0.38, c=K.g, e=0.6, seg=8)]

    def sheet(K, w, d):
        return [box(w, 1.2, d, y=-0.6, c=K.d), row(3, w * 0.3, lambda x, i: box(w * 0.12, 1.4, d * 0.86, x, -0.4, 0, K.b)), box(w * 0.9, 0.8, 0.8, y=0.6, z=d * 0.4, c=K.g, e=0.6)]

    def lamp(K, h):
        return [plt(star(6, 4.4, 3), 2, y=1, c=K.d), box(2, h, 2, c=K.l, t=0.3), con(3, 4, y=h + 1, c=K.d, pitch=-90, r2=1), cyl(2.4, 0.7, y=h + 2.9, c=K.g, e=1, seg=8)]

    def wall(K, l):
        return [box(l, 3, 3, c=K.d), row(5, l / 5, lambda x, i: box(l * 0.1, 5.4, 5, x, 0, 0, K.l if i % 2 else K.b, t=0.2))]


@world
class Bg(Kit):
    """The black glass: blades leaning on each other, edges that burn, nothing upright."""
    skin = "crystal"
    c, d, l, a, b, g, w = "#2c2634", "#15111a", "#50455c", "#ff4a30", "#3a2030", "#ff5a30", "#40e0ff"

    def blade(K, w, h, d, x, z, rot, roll, c, y=0):
        return at([box(w, h, d, 0, y, 0, c, t=0.3, roll=roll), box(0.8, 1, d * 0.6, -math.sin(math.radians(roll)) * h * 0.5, y + h * 0.96, 0, K.g, 0.6)], x, z, rot=rot)

    def house(K, w, d, h=22):
        return [K.blade(w * 0.34, h, d * 0.86, -w * 0.16, 0, 8, -26, K.c), K.blade(w * 0.3, h * 0.8, d * 0.66, w * 0.2, -d * 0.1, -14, 24, K.l), K.blade(w * 0.24, h * 0.6, d * 0.44, w * 0.1, d * 0.28, 60, 18, K.d), lit(1.2, 0, h * 0.6, -d * 0.36, c=K.w)]

    def hut(K, r, h=14):
        return [K.blade(r * 0.8, h, r * 1.7, -r * 0.3, 0, 12, -24, K.c), K.blade(r * 0.7, h * 0.7, r * 1.2, r * 0.44, r * 0.1, -20, 26, K.l)]

    def base(K, r):
        return [plt([(-r * 0.9, -r * 0.3), (-r * 0.1, -r), (r * 0.8, -r * 0.6), (r, r * 0.3), (r * 0.2, r * 0.9), (-r * 0.7, r * 0.7)], 2.4, y=1.2, c=K.d), plt([(-r * 0.5, -r * 0.4), (r * 0.5, -r * 0.6), (r * 0.6, r * 0.4), (-r * 0.4, r * 0.5)], 3, y=1.5, c=K.c)]

    def mast(K, h):
        return [box(h * 0.12, h, h * 0.2, y=0, c=K.c, t=0.8, roll=-10), box(h * 0.1, h * 0.7, h * 0.16, h * 0.1, 0, h * 0.04, K.l, t=0.8, roll=14), box(1, h * 0.7, 1, -1, h * 0.1, -h * 0.08, K.g, 0.7, roll=-10), lit(1.3, h * 0.09, h, 0, c=K.w)]

    def tank(K, r):
        return [cyl(r, r * 1.3, c=K.c, seg=5, r2=r * 0.7), cyl(r * 0.72, 0.8, y=r * 1.3, c=K.g, e=0.45, seg=5), cyl(r * 0.56, r * 0.3, y=r * 1.3, c=K.d, seg=5)]

    def dish(K, r):
        return [plt([(0, -r), (r * 0.5, -r * 0.1), (r * 0.16, r * 0.9), (-r * 0.4, r * 0.3)], 1.4, x=-r * 0.4, c=K.l, pitch=26, roll=12), plt([(0, -r), (r * 0.5, -r * 0.1), (r * 0.16, r * 0.9), (-r * 0.4, r * 0.3)], 1.4, x=r * 0.4, c=K.c, pitch=26, roll=-12, rot=10),
                lit(1.4, y=r * 0.4, c=K.g)]

    def arm(K, l):
        return [box(l, 2.4, 2, y=-1, c=K.l, pitch=30), cry(1.2, l * 0.9, y=1, c=K.g, e=0.5, seg=3, rot=90)]

    def rim(K, r):
        return around(7, r, lambda x, z, a: box(r * 0.3, 8, 1.6, x, 0, z, K.c if int(a) % 2 else K.l, rot=a + 20, pitch=24, t=0.4))

    def gun(K):
        return [box(10, 5, 9, c=K.d, t=0.4), both(box(1.6, 5, 18, 3.4, 2, -5, K.l, t=0.4, roll=16)), box(1.2, 1.2, 15, y=3.4, z=-6, c=K.g, e=0.8), lit(1, y=7, z=2, c=K.w)]

    def cargo(K, s):
        return [cyl(s * 0.46, s * 0.4, c=K.l, seg=5, r2=s * 0.26), box(s * 0.5, s * 0.5, s * 0.12, y=0.6, c=K.a, e=0.3, rot=30)]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, -d * 0.1), (-w * 0.1, -d * 0.5), (w * 0.5, -d * 0.3), (w * 0.3, d * 0.5), (-w * 0.3, d * 0.4)], 0.9, c=K.d, s="glass", e=0.05), box(w * 0.7, 0.8, 0.8, y=0.2, c=K.g, e=0.6, rot=-20)]

    def lamp(K, h):
        return [box(3, h, 4, c=K.c, t=0.8, roll=-12), box(2.4, h * 0.6, 3, 2.4, 0, 1, K.l, t=0.8, roll=16), cry(1.5, 6, y=h, c=K.g, e=0.9, seg=4, pitch=80)]

    def wall(K, l):
        return row(5, l / 5, lambda x, i: box(1.8, 7, 5, x, 0, 0, K.l if i % 2 else K.c, roll=-24 if i % 2 else 18, t=0.3))


@world
class Ar(Kit):
    """The archive moon: thin tall leaves of stone in rows, files with a gap of gold between them."""
    c, d, l, a, b, g, w = "#a39f95", "#5e5a54", "#bab6ab", "#c8a040", "#827d74", "#ffd060", "#c070ff"

    def house(K, w, d, h=18):
        n = max(4, int(round(w / 6.6)))
        s = w / n
        return [box(w, 2.4, d, c=K.d), row(n, s, lambda x, i: box(s * 0.56, h * (0.7 + 0.3 * ((i * 5) % 3) / 2), d * (0.94 - 0.16 * (i % 2)), x, 2, 0, [K.c, K.l, K.b][i % 3])), box(w * 0.96, h * 0.5, 2.6, y=2, z=d * 0.1, c=K.d),
                box(0.9, 0.9, d * 0.8, s / 2 if n % 2 else 0, 2.6, 0, K.g, 0.9)]

    def hut(K, r, h=16):
        return [row(3, r * 0.62, lambda x, i: box(r * 0.4, h * (1, 0.8, 0.9)[i], r * (1.8, 1.3, 1.6)[i], x, 0, 0, [K.c, K.b, K.l][i])), box(r * 1.6, h * 0.4, 1.6, z=0, c=K.d), lit(0.9, r * 0.3, h * 0.5, -r * 0.5, c=K.g)]

    def base(K, r):
        return [box(r * 1.8, 1.6, r * 1.8, c=K.b), box(r * 1.5, 2.4, r * 1.5, c=K.c), box(r * 1.24, 2.6, r * 1.24, c=K.d), box(r * 1.1, 3, r * 1.1, c=K.b), box(r * 1.5, 0.5, 1, y=2.3, z=-r * 0.68, c=K.g, e=0.6)]

    def mast(K, h):
        return [both(box(2, h, 6, 2.2, 0, 0, K.c, t=0.2)), box(1, h * 0.9, 1.2, y=0, c=K.g, e=0.7), box(9, 3, 9, c=K.b), box(10, 1.2, 2, y=h * 0.8, c=K.a), K.top(h + 1)]

    def tank(K, r):
        return [cyl(r, r * 1.1, c=K.c), row(5, r * 0.4, lambda x, i: box(1, r * 1.3, 2 * r * math.sqrt(max(0.05, 1 - ((i - 2) * 0.4) ** 2)), x, 0, 0, K.d)), cyl(r * 0.4, 1, y=r * 1.3, c=K.a)]

    def dish(K, r):
        return [row(5, r * 0.4, lambda x, i: box(1.2, r * 0.36, r * (1.9 - 0.4 * abs(i - 2)), x, abs(i - 2) * 1.4 - 2, 0, K.l if i % 2 else K.c, pitch=24)), box(r * 1.7, 1, 1.4, y=-2.6, c=K.d), lit(1.2, y=r * 0.5, c=K.w)]

    def arm(K, l):
        return [box(l, 4, 1, y=-2, z=-1.4, c=K.l), box(l, 4, 1, y=-2, z=1.4, c=K.c), box(l * 0.9, 0.7, 0.8, y=0.6, c=K.g, e=0.7)]

    def rim(K, r):
        return [both(box(1.8, 5, r * 1.3, r * 0.96, 0, 0, K.c)), box(r * 1.3, 5, 1.8, z=r * 0.96, c=K.b), both(box(r * 0.4, 5, 1.8, r * 0.46, 0, -r * 0.96, K.l)), both(box(3, 7, 3, r * 0.86, 0, -r * 0.86, K.a))]

    def gun(K):
        return [box(11, 3, 11, c=K.b), row(3, 3.6, lambda x, i: box(1.8, 6, 10, x, 2, 1, K.l if i % 2 else K.c)), tube(1.2, 15, 1.8, 5, -9, K.d, m=1), box(1, 0.8, 9, y=8, z=1, c=K.g, e=0.8), lit(0.9, y=9, z=6, c=K.w)]

    def cargo(K, s):
        return [row(3, s * 0.26, lambda x, i: box(s * 0.2, s * (0.7, 0.55, 0.64)[i], s * 0.8, x, 0, 0, [K.l, K.a, K.c][i]))]

    def sheet(K, w, d):
        return [row(3, w / 3, lambda x, i: box(w * 0.3, 0.8, d, x, -0.4, 0, [K.b, K.c, K.b][i])), box(w * 0.94, 1, 0.8, y=-0.2, c=K.a)]

    def lamp(K, h):
        return [box(5, 1.4, 5, c=K.b), both(box(0.8, h, 3, 1.3, 0, 0, K.c)), box(1.2, h * 0.7, 1.6, y=h * 0.3, c=K.g, e=1)]

    def wall(K, l):
        return row(7, l / 7, lambda x, i: box(l * 0.08, 4 + (i * 3) % 4, 4.4, x, 0, 0, [K.c, K.b, K.l][i % 3]))


@world
class Ga(Kit):
    """The garden under glass: houses that open like flowers, petals round a light."""
    skin = "grown"
    c, d, l, a, b, g, w = "#6e6a90", "#3c3a54", "#9a94b8", "#c8a050", "#5a7a68", "#c070ff", "#ffd060"

    def bloom(K, r, n, y, c1, c2, wide=0.36, start=0):
        return around(n, r * 0.52, lambda x, z, a: sph(0, x, y, z, c1 if int(round((a - start) * n / 360.0)) % 2 else c2, rx=r * wide * 0.9, ry=r * 0.16, rz=r * 0.52, rot=a, pitch=-14), start)

    def house(K, w, d, h=14):
        r = min(w, d) * 0.5
        x = (w / 2 - r)
        return [cyl(r * 0.5, h * 0.4, -x, 0, 0, K.d), at(K.bloom(r, 6, h * 0.5, K.c, K.l), -x), dom(r * 0.3, -x, h * 0.5, 0, K.a, ry=h * 0.3), lit(1.4, -x, h * 0.9, 0, c=K.g),
                at(K.bloom(max(r * 0.5, x), 4, h * 0.36, K.b, K.b, 0.44, 45), x + r * 0.4, r * 0.4), sph(1.8, x + r * 0.4, h * 0.5, r * 0.4, K.g, 0.9)]

    def hut(K, r, h=10):
        return [K.bloom(r, 5, h * 0.5, K.l, K.c, 0.4), sph(r * 0.26, y=h * 0.7, c=K.g, e=0.8), cyl(r * 0.4, h * 0.4, c=K.d)]

    def base(K, r):
        return [plt([(k * math.sin(math.radians(a)), -k * math.cos(math.radians(a))) for i in range(12) for a, k in ((i * 30, r if i % 2 else r * 0.72),)], 2.4, y=1.2, c=K.b), cyl(r * 0.6, 3, c=K.d)]

    def mast(K, h):
        return [cyl(1.2, h, c=K.b, seg=6), at(K.bloom(h * 0.24, 4, 0, K.l, K.c, 0.4), y=h * 0.7), at(K.bloom(h * 0.16, 4, 0, K.b, K.b, 0.4, 45), y=h * 0.35), sph(1.9, y=h, c=K.g, e=1)]

    def tank(K, r):
        return [cyl(r * 0.5, r * 0.4, c=K.d), sph(0, y=r * 0.9, c=K.l, rx=r * 0.8, ry=r * 0.9, rz=r * 0.8), around(5, r * 0.7, lambda x, z, a: sph(0, x, r * 0.5, z, K.b, rx=r * 0.3, ry=r * 0.6, rz=r * 0.14, rot=a, pitch=-20)), lit(1.1, y=r * 1.9, c=K.w)]

    def dish(K, r):
        return [around(7, r * 0.55, lambda x, z, a: sph(0, x, -z * 0.4 + 1, z, K.l if int(a * 7 / 360) % 2 else K.c, rx=r * 0.24, ry=0.9, rz=r * 0.46, rot=a)), sph(r * 0.24, y=1.4, c=K.a), horn(0.9, r * 0.8, y=r * 0.4, c=K.g, e=0.6, pitch=60)]

    def arm(K, l):
        return [sph(0, c=K.b, rx=l * 0.5, ry=1.2, rz=1.4), row(4, l * 0.24, lambda x, i: sph(0, x, 0.6, 2.2 if i % 2 else -2.2, K.l, rx=1.7, ry=0.7, rz=3.4, rot=30 if i % 2 else -30))]

    def rim(K, r):
        return around(9, r, lambda x, z, a: sph(0, x, 1.6, z, K.b if int(a) % 80 else K.l, rx=r * 0.16, ry=1.8, rz=r * 0.3, rot=a + 60))

    def gun(K):
        return [sph(0, y=3, c=K.d, rx=6, ry=4, rz=6), around(5, 5, lambda x, z, a: sph(0, x, 4.6, z, K.l, rx=2.4, ry=1, rz=4.4, rot=a), 36), con(2, 14, 0, 4.6, -8, K.b, r2=1.2), sph(2.2, y=6.6, c=K.g, e=1)]

    def cargo(K, s):
        return [sph(0, y=s * 0.2, c=K.b, rx=s * 0.4, ry=s * 0.24, rz=s * 0.4), sph(s * 0.2, y=s * 0.42, c=K.a)]

    def sheet(K, w, d):
        return [plt([(0, -d * 0.5), (w * 0.4, -d * 0.36), (w * 0.5, 0), (w * 0.2, d * 0.5), (-w * 0.2, d * 0.5), (-w * 0.5, 0), (-w * 0.4, -d * 0.36)], 0.7, c=K.l, s="plain"), box(0.9, 0.9, d * 0.9, y=-0.2, c=K.b)]

    def lamp(K, h):
        return [beam(-2, 0, 2, 0, h, -1, 1.1, K.b), around(4, 2.8, lambda x, z, a: sph(0, x, h, z - 1, K.l, rx=1.5, ry=0.7, rz=2.8, rot=a)), sph(1.7, y=h + 0.8, z=-1, c=K.w, e=1), sph(3, c=K.d, ry=1.4)]

    def wall(K, l):
        return row(4, l / 4, lambda x, i: [sph(0, x, 1, 0, K.b, rx=l * 0.15, ry=2.6, rz=3), sph(1.2, x, 3.6, 0, [K.a, K.l][i % 2])])


@world
class Nc(Kit):
    """Nadir's core: spheres held in rings that lean, nothing rests on the ground it stands on."""
    c, d, l, a, b, g, w = "#44326a", "#1f1636", "#7866a0", "#c8a050", "#2c3a6a", "#c090ff", "#ffd060"

    def house(K, w, d, h=16):
        r = min(w, d) * 0.5
        x = w / 2 - r
        return [cyl(r * 0.5, 3, -x, 0, 0, K.d), sph(r * 0.56, -x, h * 0.6, 0, K.c), tor(r * 0.8, r * 0.09, -x, h * 0.6, 0, K.l, pitch=24, roll=12), tor(r * 0.98, r * 0.05, -x, h * 0.6, 0, K.a, pitch=-14, roll=-20), box(r * 0.1, 1, r * 0.9, -x, h * 0.6 + r * 0.55, 0, K.g, 0.9),
                sph(max(x, r * 0.3) * 0.8, x + r * 0.3, h * 0.4, r * 0.5, K.b), tor(max(x, r * 0.3) * 1.1, 0.8, x + r * 0.3, h * 0.4, r * 0.5, K.l, roll=24)]

    def hut(K, r, h=12):
        return [cyl(r * 0.4, 3, c=K.d), sph(r * 0.6, y=h * 0.6, c=K.b), tor(r * 0.9, r * 0.1, y=h * 0.6, c=K.l, pitch=20), lit(1.2, y=h * 0.6 + r * 0.62, c=K.g)]

    def base(K, r):
        return [tor(r * 0.9, r * 0.1, y=1.2, c=K.l), tor(r * 0.56, r * 0.09, y=1.2, c=K.c), around(4, r * 0.72, lambda x, z, a: box(r * 0.12, 2.4, r * 0.36, x, 0, z, K.d, rot=a), 45), cyl(r * 0.4, 3, c=K.d)]

    def mast(K, h):
        return [cyl(1.1, h, c=K.l, seg=6), tor(h * 0.22, 0.9, y=h * 0.35, c=K.c), tor(h * 0.15, 0.8, y=h * 0.62, c=K.a, pitch=16), tor(h * 0.09, 0.7, y=h * 0.85, c=K.l, roll=20), sph(1.8, y=h, c=K.g, e=1)]

    def tank(K, r):
        return [sph(r * 0.78, y=r, c=K.b), tor(r * 0.96, r * 0.08, y=r, c=K.a), tor(r * 0.96, r * 0.08, y=r, c=K.l, pitch=90, rot=35), cyl(r * 0.4, r * 0.4, c=K.d)]

    def dish(K, r):
        return [tor(r, r * 0.08, c=K.l, pitch=32), tor(r * 0.62, r * 0.07, y=0, c=K.a, pitch=32), sph(r * 0.3, c=K.g, e=0.7), both(box(r * 0.7, 0.8, 0.8, r * 0.64, -0.4, 0, K.c))]

    def arm(K, l):
        return [can(1.2, l, c=K.c, rot=90, seg=8), row(3, l * 0.36, lambda x, i: tor(2.6, 0.7, x, 0, 0, K.l, roll=90, seg=8)), sph(1.7, l * 0.48, c=K.g, e=1)]

    def rim(K, r):
        return [tor(r, 0.8, y=5, c=K.l), around(5, r, lambda x, z, a: sph(2, x, 5, z, K.a if a else K.g, 0 if a else 0.8, seg=10))]

    def gun(K):
        return [sph(5.4, y=4, c=K.c), tor(7.6, 1, y=4, c=K.l, pitch=-10), tube(1.4, 14, 0, 4, -10, K.a), tor(3, 0.8, y=4, z=-9, c=K.l, pitch=90, seg=8), tor(2.4, 0.7, y=4, z=-13, c=K.g, e=0.7, pitch=90, seg=8), lit(1, y=9.6, c=K.w)]

    def cargo(K, s):
        return [sph(s * 0.32, y=s * 0.3, c=K.b), tor(s * 0.44, s * 0.07, y=s * 0.3, c=K.a, pitch=18)]

    def sheet(K, w, d):
        return [plt(ngon(12, w * 0.5, 0, d * 0.5), 0.7, c=K.b, e=0.06), plt(ngon(10, w * 0.26, 0, d * 0.26), 1.2, c=K.l), lit(0.8, y=0.9, c=K.g)]

    def lamp(K, h):
        return [tor(3.4, 0.9, y=0.8, c=K.c, seg=8), cyl(0.8, h, c=K.l, seg=6), sph(1.9, y=h, c=K.g, e=1, seg=8), tor(3, 0.5, y=h, c=K.a, pitch=24, seg=8)]

    def wall(K, l):
        return [box(l, 0.8, 0.8, y=2.4, c=K.l), row(4, l / 4, lambda x, i: tor(l * 0.1, 0.8, x, 2.4, 0, K.a if i % 2 else K.c, roll=60, seg=8))]


@world
class Rs(Kit):
    """The ash ring: hulls of dead ships turned keel up and lived in, ribs bare, orange rust guards."""
    c, d, l, a, b, g, w = "#5e636a", "#2c3034", "#878d94", "#d8762a", "#6e4c36", "#ff9a30", "#ff4040"

    def house(K, w, d, h=14):
        return [hul(d * 0.98, w * 0.8, h * 1.7, y=1, c=K.c, shape="wedge", belly=0.1), box(2.4, 2.4, d * 0.9, y=h * 0.72, z=d * 0.03, c=K.a), row(3, d * 0.2, lambda z, i: tor(w * (0.32 + i * 0.045), 1.1, 0, 0, z + d * 0.14, K.d, pitch=90)),
                box(w * 0.5, h * 0.44, 4, z=d * 0.47, c=K.b), both(lit(1.1, w * 0.16, h * 0.44, d * 0.5, c=K.g))]

    def hut(K, r, h=10):
        return [hul(r * 2.1, r * 1.5, h * 1.5, y=1, c=K.b, shape="cigar", belly=0.1), box(1.8, 1.8, r * 1.9, y=h * 0.7, c=K.l), box(r * 0.7, h * 0.4, r * 0.4, z=-r * 0.94, c=K.d), lit(0.9, y=h * 0.5, z=-r * 1.1, c=K.g)]

    def base(K, r):
        return [plt([(-r * 0.7, -r), (r * 0.7, -r), (r * 0.94, r * 0.5), (r * 0.4, r), (-r * 0.4, r), (-r * 0.94, r * 0.5)], 2.6, y=1.3, c=K.d), row(3, r * 0.56, lambda z, i: box(r * 1.5, 3.2, 1.8, 0, 0, z, K.l)), box(2, 3.4, r * 1.8, c=K.a)]

    def mast(K, h):
        return [box(3, h, 3, c=K.l, t=0.5), beam(0, h * 0.9, 0, h * 0.34, h * 0.4, h * 0.1, 0.8, K.d), box(h * 0.4, 1.6, 1.6, h * 0.06, h * 0.68, 0, K.a, roll=8), box(7, 2, 5, c=K.b), K.top(h + 1)]

    def tank(K, r):
        return [can(r * 0.8, r * 1.8, y=r * 0.7, c=K.l), con(r * 0.8, r * 0.6, 0, r * 0.7, -r * 1.2, K.a, r2=r * 0.3), both(box(1.4, 1.4, r * 1.7, r * 0.5, r * 1.2, 0, K.d))]

    def dish(K, r):
        return [cyl(r, 1.4, y=-0.7, c=K.b, pitch=36, seg=9), plt([(0, 0), (-r * 0.9, -r * 0.2), (-r * 0.4, -r * 0.94), (r * 0.5, -r * 0.8)], 1.6, y=0.8, c=K.l, pitch=36), beam(0, 0, 0, r * 0.2, r * 0.8, -r * 0.5, 1, K.d), lit(1.2, r * 0.2, r * 0.8, -r * 0.5, c=K.w)]

    def arm(K, l):
        return [hul(l, 3.4, 3.4, c=K.c, shape="wedge", rot=-90), box(l * 0.8, 1, 1, y=1.4, c=K.a), box(3, 3, 4, -l * 0.4, -1.5, 0, K.d)]

    def rim(K, r):
        return around(10, r, lambda x, z, a: beam(x, 0, z, x * 0.82, 7, z * 0.82, 1.5, K.l if int(a) % 72 else K.a))

    def gun(K):
        return [hul(15, 11, 8, y=2.4, c=K.c, shape="wedge"), box(12, 2, 4, y=2, z=4, c=K.a), tube(1.9, 16, 2.8, 4, -8, K.d, m=1), box(2, 2, 8, y=5, z=2, c=K.l), lit(0.9, y=7.8, z=4, c=K.w)]

    def cargo(K, s):
        return [can(s * 0.3, s * 0.9, y=s * 0.3, c=K.b, rot=25, seg=10), box(s * 0.7, s * 0.14, s * 0.16, y=s * 0.5, c=K.a, rot=25)]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, -d * 0.4), (w * 0.4, -d * 0.5), (w * 0.5, d * 0.36), (w * 0.1, d * 0.5), (-w * 0.44, d * 0.42)], 0.8, c=K.b), box(w * 0.86, 1, 1.2, y=-0.3, z=-d * 0.14, c=K.l, rot=4)]

    def lamp(K, h):
        return [box(4, 2, 5, c=K.b), beam(-1, 0, 1, 1, h, -2, 1.3, K.l), can(1.9, 3, 1, h, -3, K.a, seg=8), lit(1.6, 1, h, -5, c=K.g)]

    def wall(K, l):
        return [box(l, 2, 2.4, c=K.d), row(4, l / 4, lambda x, i: beam(x, 0, -2.4, x + 1.4, 6, 2, 1.6, K.a if i % 2 else K.l))]


@world
class Po(Kit):
    """Hesperos' pole: folded tents like pyramids in the snow, struts at the edges, green light at the tip."""
    c, d, l, a, b, g, w = "#566a7a", "#26323e", "#90a6b4", "#d0683a", "#3c5866", "#70ffb0", "#ff6040"

    def tent(K, r, h, x=0, z=0, c=None, rot=45, seg=4):
        return at([cyl(r, h, c=c or K.c, seg=seg, r2=r * 0.05, rot=rot), around(seg, r * 0.5, lambda X, Z, a: beam(X * 1.96, 0.3, Z * 1.96, 0, h + 0.4, 0, 0.9, K.d), rot + 90), lit(1.2, y=h + 0.8, c=K.g)], x, z)

    def house(K, w, d, h=16):
        r = min(w, d) * 0.62
        s = max(w, d) - min(w, d)
        return [K.tent(r, h, -(w / 2 - r * 0.72) if w > d else 0, -(d / 2 - r * 0.72) if d >= w else 0), K.tent(r * 0.56, h * 0.6, w / 2 - r * 0.42, d / 2 - r * 0.42, K.l), box(5, 5, 5, -(w / 2 - r * 0.72) if w > d else 0, 0, -d / 2 + 2, K.a)]

    def hut(K, r, h=11):
        return [K.tent(r * 1.05, h, 0, 0, K.l, 30, 6)[:3], cyl(r * 0.24, h * 0.5, y=h * 0.7, c=K.a, seg=6), box(r * 0.5, 3.4, r * 0.6, z=-r * 0.9, c=K.d)]

    def base(K, r):
        return [cyl(r * 1.2, 1.4, c=K.l, seg=4, rot=45, r2=r * 1.1), cyl(r * 0.9, 3, c=K.b, seg=4, rot=0), around(4, r * 0.98, lambda x, z, a: box(2, 4, 2, x, 0, z, K.a), 45)]

    def mast(K, h):
        return [cyl(h * 0.16, h * 0.5, c=K.b, seg=4, r2=1, rot=45), cyl(0.9, h * 0.7, y=h * 0.3, c=K.l, seg=5), box(h * 0.24, 0.9, 0.9, y=h * 0.8, c=K.a, rot=45), box(h * 0.24, 0.9, 0.9, y=h * 0.8, c=K.a, rot=-45), lit(1.5, y=h + 1, c=K.g)]

    def tank(K, r):
        return [cyl(r * 1.1, r, c=K.b, seg=4, rot=45, r2=r * 0.8), cyl(r * 0.8, r * 0.5, y=r, c=K.l, seg=4, rot=45, r2=r * 0.2), box(r * 0.4, 2, r * 0.4, y=r * 1.5, c=K.a), both(box(1.4, r * 0.8, r * 1.2, r * 0.76, 0, 0, K.d))]

    def dish(K, r):
        return [cyl(r * 1.1, r * 0.3, y=-r * 0.2, c=K.l, seg=4, r2=r * 0.4, rot=0, pitch=26), cyl(r * 0.36, 1.2, y=r * 0.12, c=K.g, e=0.45, seg=4, pitch=26), box(1, 1, r * 1.8, y=0.4, c=K.d, pitch=26, rot=0)]

    def arm(K, l):
        return [cyl(2, l, y=-l / 2, c=K.b, seg=4, roll=90, r2=1), box(l * 0.8, 0.8, 0.8, y=1.2, c=K.l), box(2, 4, 4, -l * 0.44, -2, 0, K.a)]

    def rim(K, r):
        return around(8, r, lambda x, z, a: cyl(r * 0.22, 6, x, 0, z, K.l if int(a) % 90 else K.a, seg=4, r2=0.4, rot=a + 45), 22.5)

    def gun(K):
        return [cyl(8, 7, c=K.c, seg=4, rot=45, r2=2.4), box(2.4, 2.4, 14, y=2.4, z=-8, c=K.d), both(tube(0.9, 12, 2.6, 2.6, -10, K.l)), box(1.2, 1, 6, y=6.6, c=K.a), lit(1.1, y=8, c=K.g)]

    def cargo(K, s):
        return [cyl(s * 0.52, s * 0.3, c=K.a, seg=4, rot=45), cyl(s * 0.52, s * 0.3, y=s * 0.3, c=K.l, seg=4, rot=45, r2=s * 0.1)]

    def sheet(K, w, d):
        return [plt([(0, -d * 0.6), (w * 0.5, 0), (0, d * 0.6), (-w * 0.5, 0)], 0.7, c=K.b), box(w, 0.9, 0.8, y=-0.2, c=K.l), box(0.8, 0.9, d * 1.1, y=-0.2, c=K.l)]

    def lamp(K, h):
        return [cyl(3.6, 5, c=K.b, seg=4, r2=1, rot=45), cyl(0.8, h, c=K.l, seg=5), cry(1.9, 6, y=h, c=K.g, e=1, seg=4, pitch=90)]

    def wall(K, l):
        return row(4, l / 4, lambda x, i: cyl(l * 0.17, 5, x, 0, 0, K.l if i % 2 else K.a, seg=4, r2=l * 0.05, rot=45))


@world
class Cm(Kit):
    """The cinder moons: ring walls piled round a sunk lid, slits that shine, frost at the seams."""
    c, d, l, a, b, g, w = "#4c4852", "#1f1d25", "#77727e", "#7d9cc8", "#5c5046", "#a8c8ff", "#c070ff"

    def pit(K, r, x=0, z=0, n=9, h=5, c=None):
        return at([around(n, r * 0.86, lambda X, Z, a: sph(0, X, 0.6, Z, K.b if int(a / 40) % 3 == 0 else K.c, rx=r * 0.36, ry=h, rz=r * 0.22, rot=a, noise=0.2, s="rock")), cyl(r * 0.7, h * 0.6, c=c or K.l, seg=9), box(r * 1.1, 0.7, 1, y=h * 0.6, c=K.g, e=0.8), cyl(r * 0.24, h, c=K.d, seg=8)], x, z)

    def house(K, w, d, h=9):
        r = min(w, d) * 0.5
        return [K.pit(r, -(w / 2 - r), -(d / 2 - r), 9, h * 0.8), box(max(4, w - 2 * r) + r * 0.6, h * 0.6, r * 0.6, w / 2 - (w - 2 * r) / 2 - r * 0.5, 0, r * 0.3, K.c), cyl(r * 0.4, h * 0.8, w / 2 - r * 0.42, 0, d / 2 - r * 0.42, K.a, seg=9), cyl(r * 0.24, 1, w / 2 - r * 0.42, h * 0.8, d / 2 - r * 0.42, K.d, seg=8)]

    def hut(K, r, h=8):
        return [K.pit(r, n=6, h=h * 0.5, c=K.a)]

    def base(K, r):
        return [around(7, r * 0.82, lambda x, z, a: sph(0, x, 0.4, z, K.c, rx=r * 0.4, ry=3, rz=r * 0.2, rot=a, noise=0.2, s="rock")), cyl(r * 0.72, 3, c=K.d, seg=9)]

    def mast(K, h):
        return [sph(0, c=K.c, rx=h * 0.18, ry=4, rz=h * 0.15, noise=0.2, s="rock"), cyl(1.6, h * 0.6, c=K.l, seg=6, r2=1), box(h * 0.3, 1, 1.2, y=h * 0.6, c=K.a), cyl(0.7, h * 0.4, y=h * 0.6, c=K.l, seg=5), lit(1.3, h * 0.13, h * 0.66, 0, c=K.g), K.top(h + 0.6)]

    def tank(K, r):
        return [cyl(r * 0.96, 3, c=K.d, seg=9), dom(r * 0.76, y=2, c=K.a, ry=r * 1.1), row(3, r * 0.44, lambda x, i: tor(r * 0.8 - abs(i - 1) * r * 0.12, 0.8, x, 2, 0, K.c, roll=90))]

    def dish(K, r):
        return [cyl(r, 2.4, y=-1.6, c=K.c, r2=r * 0.8, seg=9), cyl(r * 0.7, 1, y=0.8, c=K.d, seg=9), cyl(r * 0.34, 1.6, y=1, c=K.a, seg=9), around(3, r * 0.66, lambda x, z, a: box(1.2, 1, r * 0.6, x, 1, z, K.g, 0.5, rot=a))]

    def arm(K, l):
        return [box(l, 2.6, 2.6, y=-1.3, c=K.c, t=0.2), box(l * 0.5, 1, 1, y=1.2, c=K.a), box(l * 0.12, 4, 4, l * 0.42, -2, 0, K.l)]

    def rim(K, r):
        return around(9, r, lambda x, z, a: sph(0, x, 1, z, K.c if int(a) % 80 else K.b, rx=r * 0.26, ry=4, rz=r * 0.15, rot=a, noise=0.22, s="rock"))

    def gun(K):
        return [cyl(6.6, 4, c=K.l, seg=9, r2=5), box(3, 3, 5, y=3.4, z=-1, c=K.c), tube(1.8, 15, 0, 5, -9, K.d), both(box(1.4, 2, 9, 4, 2, -2, K.a)), box(3, 0.8, 1, y=6.6, z=1, c=K.g, e=0.9), lit(0.9, y=7, z=3, c=K.w)]

    def cargo(K, s):
        return [sph(0, y=s * 0.26, c=K.l, rx=s * 0.3, ry=s * 0.3, rz=s * 0.46), box(s * 0.68, s * 0.12, s * 0.14, y=s * 0.24, c=K.a), box(s * 0.12, s * 0.12, s * 0.7, y=s * 0.5, c=K.g, e=0.5)]

    def sheet(K, w, d):
        return [plt([(-w * 0.5, -d * 0.24), (-w * 0.24, -d * 0.5), (w * 0.24, -d * 0.5), (w * 0.5, -d * 0.24), (w * 0.5, d * 0.24), (w * 0.24, d * 0.5), (-w * 0.24, d * 0.5), (-w * 0.5, d * 0.24)], 0.9, c=K.d), box(w * 0.8, 1, d * 0.24, y=-0.3, c=K.a), box(w * 0.7, 0.6, 0.8, y=0.6, z=d * 0.3, c=K.g, e=0.5)]

    def lamp(K, h):
        return [sph(0, c=K.c, rx=4, ry=2.6, rz=3.6, noise=0.2, s="rock"), box(1.4, h * 0.8, 1.4, c=K.l), box(1.8, h * 0.3, 1.8, y=h * 0.7, c=K.g, e=1), box(3, 1, 3, y=h, c=K.d)]

    def wall(K, l):
        return [row(4, l / 4, lambda x, i: sph(0, x, 0.8, (i % 2) * 1.4 - 0.7, K.b if i % 2 else K.c, rx=l * 0.16, ry=4, rz=3, noise=0.24, s="rock")), box(l * 0.8, 0.8, 1, y=3.6, c=K.a)]


@world
class Kv(Kit):
    """Kalliope by night: vaults shaped like keyholes, round lids with spokes, violet light in the slot."""
    c, d, l, a, b, g, w = "#434052", "#1e1c26", "#6a657a", "#c0a04c", "#544a70", "#b080ff", "#ffd060"

    def lid(K, r, y, x=0, z=0, n=6):
        return at([cyl(r, 2.4, y=y, c=K.l), cyl(r * 0.84, 0.8, y=y + 2.2, c=K.b), around(n, r * 0.44, lambda X, Z, a: box(1.4, 1.2, r * 0.7, X, y + 2.4, Z, K.d, rot=a)), cyl(r * 0.24, 2.4, y=y + 2, c=K.a, seg=8)], x, z)

    def house(K, w, d, h=12):
        r = min(w * 0.5, d * 0.36)
        return [cyl(r, h * 0.7, 0, 0, d / 2 - r, K.c), box(r * 1.1, h * 0.55, d - r, 0, 0, -r * 0.5, K.c), K.lid(r * 0.78, h * 0.7, 0, d / 2 - r), box(r * 0.3, 1, d - 2 * r, 0, h * 0.55, -r * 1.05, K.g, 0.7), both(box(max(3, w / 2 - r * 0.6), h * 0.35, d * 0.34, w / 2 - max(3, w / 2 - r * 0.6) / 2, 0, -d * 0.22, K.d))]

    def hut(K, r, h=10):
        return [cyl(r * 0.92, h * 0.6, c=K.c), K.lid(r * 0.66, h * 0.6, n=4), box(r * 0.8, h * 0.4, r * 0.7, z=-r * 0.9, c=K.d), box(r * 0.2, 0.8, r * 0.6, z=-r * 0.94, y=h * 0.4, c=K.g, e=0.8)]

    def base(K, r):
        return [cyl(r, 2.2, c=K.d), cyl(r * 0.86, 2.8, c=K.c), around(6, r * 0.7, lambda x, z, a: box(r * 0.16, 0.8, r * 0.3, x, 2.6, z, K.l, rot=a)), cyl(r * 0.5, 3.2, c=K.b)]

    def mast(K, h):
        return [cyl(3.4, h * 0.9, c=K.c, r2=2, seg=8), cyl(4, 1.6, y=h * 0.45, c=K.a, seg=8), cyl(4.6, 2, y=h * 0.86, c=K.l), box(1.6, 1, 7, y=h * 0.87 + 2, c=K.g, e=0.9), box(1.4, h * 0.4, 1, z=-3, y=h * 0.3, c=K.g, e=0.6), lit(1, y=h + 1.4, c=K.w)]

    def tank(K, r):
        return [cyl(r, r * 0.9, c=K.b), K.lid(r * 0.86, r * 0.9, n=3), both(box(r * 0.3, r * 0.6, r * 0.6, r * 0.96, 0, 0, K.d))]

    def dish(K, r):
        return [cyl(r, 1.8, y=-0.9, c=K.c, pitch=22), around(8, r * 0.72, lambda x, z, a: box(1, 1.2, r * 0.42, x, 0.4 - z * 0.4, z, K.l, rot=a)), cyl(r * 0.34, 2.4, y=-0.6, c=K.a, pitch=22), lit(1.4, y=r * 0.36, z=-r * 0.1, c=K.g)]

    def arm(K, l):
        return [box(l, 2.4, 2, y=-1.2, c=K.l), cyl(3.4, 3, -l * 0.42, -1.5, 0, K.b), cyl(1.6, 3.4, -l * 0.42, -1.5, 0, K.a, seg=8), box(2, 2, 5, l * 0.4, -1, 1.4, K.l), box(2, 2, 4, l * 0.28, -1, 1.2, K.l)]

    def rim(K, r):
        return [tor(r, 1.4, y=1.6, c=K.c), around(8, r, lambda x, z, a: box(1.6, 4, 5, x, 0, z, K.l if int(a) % 90 else K.a, rot=a))]

    def gun(K):
        return [cyl(6.4, 5, c=K.c), cyl(5, 1.2, y=5, c=K.l), box(4.4, 3.6, 12, y=1.4, z=-7, c=K.b), tube(1.4, 9, 0, 3.4, -15, K.d), box(1.2, 0.8, 9, y=5, z=-8, c=K.g, e=0.8), cyl(1.8, 1.6, y=6, c=K.a, seg=8)]

    def cargo(K, s):
        return [cyl(s * 0.4, s * 0.4, c=K.b, seg=10), cyl(s * 0.26, s * 0.1, y=s * 0.4, c=K.a, seg=8), box(s * 0.36, s * 0.3, s * 0.5, z=-s * 0.3, c=K.b)]

    def sheet(K, w, d):
        return [plt([(-w * 0.18, -d * 0.5), (w * 0.18, -d * 0.5), (w * 0.18, -d * 0.1), (w * 0.5, d * 0.12), (w * 0.3, d * 0.5), (-w * 0.3, d * 0.5), (-w * 0.5, d * 0.12), (-w * 0.18, -d * 0.1)], 0.9, c=K.b), cyl(w * 0.16, 1, y=0, z=d * 0.2, c=K.a, seg=8)]

    def lamp(K, h):
        return [cyl(3.6, 2, c=K.d), cyl(1.4, h * 0.8, c=K.c, seg=8), cyl(2.6, 3, y=h * 0.8, c=K.g, e=0.9, seg=8), cyl(3.2, 1, y=h * 0.8 + 3, c=K.l), cyl(1, 1.4, y=h * 0.8 + 4, c=K.a, seg=6)]

    def wall(K, l):
        return [box(l, 4, 2.4, c=K.c), row(3, l * 0.36, lambda x, i: [cyl(3.2, 5, x, 0, 0, K.l), cyl(1.2, 5.6, x, 0, 0, K.g if i == 1 else K.a, 0.7 if i == 1 else 0, seg=8)])]


@world
class Gh(Kit):
    """The gate harbour: boxes piled crosswise between scaffolds, awnings, stairs nailed on later."""
    c, d, l, a, b, g, w = "#7e6c48", "#3f3526", "#a8966c", "#c05038", "#4e6e72", "#ffb040", "#ff4040"

    def poles(K, w, d, h):
        return [both(box(1.2, h, 1.2, w / 2, 0, d / 2, K.l)), both(box(1.2, h, 1.2, w / 2, 0, -d / 2, K.l))]

    def house(K, w, d, h=16):
        return [both(box(w * 0.42, h * 0.5, d * 0.94, w * 0.25, 0, 0, K.c)), box(w * 0.92, h * 0.4, d * 0.34, y=h * 0.5, z=d * 0.22, c=K.b), box(w * 0.8, h * 0.3, d * 0.28, y=h * 0.5, z=-d * 0.24, c=K.a, rot=5), K.poles(w * 0.98, d * 0.8, h * 1.1),
                box(w * 1.04, 0.9, 1.2, y=h * 1.1, z=d * 0.4, c=K.l), row(3, w * 0.3, lambda x, i: box(w * 0.16, 0.7, d * 0.18, x, h * 0.44, -d * 0.5, [K.l, K.a, K.l][i], pitch=-16)), lit(1, y=h * 0.5, z=-d * 0.5, c=K.g)]

    def hut(K, r, h=12):
        return [box(r * 1.7, h * 0.5, r * 1.1, z=r * 0.2, c=K.b), box(r * 0.9, h * 0.4, r * 1.6, -r * 0.3, h * 0.5, 0, K.c), box(r * 1.5, 0.7, r * 0.5, y=h * 0.5, z=-r * 0.74, c=K.a, pitch=-14), lit(0.9, r * 0.5, h * 0.56, -r * 0.4, c=K.g)]

    def base(K, r):
        return [K.poles(r * 1.7, r * 1.7, 6), both(box(1.4, 1.2, r * 1.8, r * 0.84, 2, 0, K.l)), both(box(1.4, 1.2, r * 1.8, r * 0.3, 2, 0, K.d)), row(4, r * 0.44, lambda z, i: box(r * 1.7, 0.8, r * 0.3, 0, 2.4, z, K.c if i % 2 else K.l))]

    def mast(K, h):
        return [K.poles(6, 6, h * 0.8), row(3, h * 0.24, lambda y, i: box(8 - i, 1, 8 - i, 0, h * 0.5 + y, 0, K.d if i % 2 else K.c)), box(1.2, h * 0.3, 1.2, y=h * 0.74, c=K.l), box(6, 4, 0.8, 3, h * 0.88, 0, K.a), K.top(h + 1.4)]

    def tank(K, r):
        return [can(r * 0.62, r * 1.9, r * 0.36 * -1, r * 0.6, 0, K.b), can(r * 0.62, r * 1.7, r * 0.6, r * 0.6, 0, K.c), can(r * 0.54, r * 1.4, r * 0.1, r * 1.4, 0, K.a), K.poles(r * 2.2, r * 1.2, r * 1.2)]

    def dish(K, r):
        return [cyl(r * 0.94, 1.2, y=-0.6, c=K.c, pitch=35), box(r * 0.9, 1.4, r * 0.8, r * 0.3, -0.4, -r * 0.2, K.b, pitch=35), both(beam(r * 0.8, -r * 0.6, r * 0.2, 0, r * 0.7, -r * 0.4, 0.9, K.l)), lit(1.2, y=r * 0.7, z=-r * 0.4, c=K.w)]

    def arm(K, l):
        return [box(l, 1.2, 1.2, y=1, c=K.l), box(l, 1.2, 1.2, y=-2, c=K.l), row(4, l / 4, lambda x, i: box(l * 0.28, 0.9, 1, x, -0.5, 0, K.d, roll=34 if i % 2 else -34)), box(4, 4, 4, -l * 0.42, -2, 0, K.a)]

    def rim(K, r):
        return around(8, r, lambda x, z, a: [box(1, 6, 1, x, 0, z, K.l, rot=a), box(r * 0.62, 0.8, 0.8, x, 4.6, z, K.a if int(a) % 90 else K.d, rot=a)])

    def gun(K):
        return [box(10, 4, 10, c=K.b), K.poles(12, 9, 8), box(13, 0.8, 5, y=8, z=3, c=K.a), tube(1.3, 14, 2.6, 3, -10, K.d, m=1), tube(1.3, 12, 0, 5, -9, K.d), lit(0.9, y=9.4, z=3, c=K.w)]

    def cargo(K, s):
        return [box(s * 0.5, s * 0.46, s * 0.9, c=K.a, rot=8), box(s * 0.8, s * 0.36, s * 0.44, y=s * 0.46, c=K.b, rot=-6)]

    def sheet(K, w, d):
        return [row(5, w / 5, lambda x, i: box(w * 0.19, 0.6, d, x, -0.3, 0, K.l if i % 2 else K.a, s="plain")), box(w * 1.04, 0.9, 0.9, y=-0.6, z=d * 0.46, c=K.d)]

    def lamp(K, h):
        return [box(1.4, h, 1.4, c=K.l), box(7, 1, 1, 2.6, h - 1, 0, K.d), beam(0, h * 0.6, 0, 5, h - 1, 0, 0.7, K.d), box(2.4, 2.8, 2.4, 5, h - 4.4, 0, K.g, 1), box(4, 1.4, 4, c=K.c)]

    def wall(K, l):
        return [box(l, 0.9, 1.2, y=4, c=K.l), box(l, 0.9, 1.2, y=1.6, c=K.a), row(4, l / 4, lambda x, i: beam(x - 1, 0, -2.4, x + 1, 6, 1.4, 1, K.d))]


@world
class Au(Kit):
    """The auditors' court: everything mirrored about its middle, columns, steps, one red seal."""
    c, d, l, a, b, g, w = "#a8a296", "#5f594f", "#bfb9ac", "#b02a2a", "#857d70", "#ffd060", "#ff4040"

    def house(K, w, d, h=14):
        return [box(w, 1.6, d, c=K.b), box(w * 0.92, 3, d * 0.92, c=K.c), box(w * 0.6, h * 0.8, d * 0.6, y=2, c=K.d), gable(w * 0.62, d * 0.7, h * 0.8 + 1, h * 0.3, K.l, 1, "z" if d >= w else "x"),
                both(row(3, d * 0.34, lambda z, i: cyl(w * 0.045, h * 0.7, w * 0.4, 2, z, K.l, seg=8))), cyl(w * 0.1, 1, y=h * 1.14, c=K.a, seg=8), box(w * 0.3, 1, 2, y=3, z=-d * 0.44, c=K.g, e=0.6)]

    def hut(K, r, h=12):
        return [box(r * 1.8, 2, r * 1.8, c=K.b), cyl(r * 0.6, h * 0.7, c=K.d, seg=8), around(8, r * 0.76, lambda x, z, a: cyl(r * 0.1, h * 0.7, x, 1, z, K.l, seg=6), 22.5), cyl(r * 0.92, h * 0.3, y=h * 0.7, c=K.c, r2=r * 0.3), cyl(r * 0.22, 1, y=h, c=K.a, seg=8)]

    def base(K, r):
        return [box(r * 1.9, 1.2, r * 1.2, c=K.b), box(r * 1.2, 1.2, r * 1.9, c=K.b), cyl(r * 0.78, 2.4, c=K.c), cyl(r * 0.6, 3.2, c=K.l), tor(r * 0.68, 0.5, y=2.5, c=K.a)]

    def mast(K, h):
        return [box(8, 3, 8, c=K.b), cyl(2.6, h * 0.8, c=K.l, seg=10, r2=2.2), box(6, 2, 6, y=h * 0.8, c=K.c), both(sph(1.5, 4.6, h * 0.82, 0, K.a, seg=8)), box(1, h * 0.2, 1, y=h * 0.8, c=K.d), lit(1.2, y=h + 1, c=K.w)]

    def tank(K, r):
        return [box(r * 1.7, 2, r * 1.7, c=K.b), cyl(r * 0.7, r * 1.1, c=K.c, r2=r * 0.86), cyl(r * 0.94, 1.6, y=r * 1.1, c=K.l), dom(r * 0.5, y=r * 1.1 + 1.6, c=K.d, ry=r * 0.4), cyl(r * 0.2, 1, y=r * 1.5 + 1.6, c=K.a, seg=8)]

    def dish(K, r):
        return [cyl(r, 1.6, y=-0.8, c=K.l, pitch=30), tor(r * 0.8, 0.6, y=0.2, c=K.a, pitch=30), box(1.6, 1.2, r * 1.8, y=0, c=K.b, pitch=30), box(r * 1.8, 1.2, 1.6, y=0, c=K.b, pitch=30), lit(1.4, y=r * 0.3, c=K.g)]

    def arm(K, l):
        return [box(l, 1.8, 2.4, y=-0.9, c=K.l), both(cyl(3, 1, l * 0.44, 0.9, 0, K.a, seg=8)), box(3.4, 3.4, 3.4, y=-1.4, c=K.d)]

    def rim(K, r):
        return around(12, r, lambda x, z, a: [cyl(1.5, 6, x, 0, z, K.l, seg=8), box(r * 0.42, 1.2, 3, x, 6, z, K.c, rot=a) if int(a) % 90 else None])

    def gun(K):
        return [box(12, 3, 12, c=K.b), box(8, 4, 8, y=3, c=K.c), both(tube(1.3, 15, 3, 4.6, -10, K.d)), cyl(3, 1, y=7, c=K.a, seg=8), both(box(1.6, 5, 1.6, 5, 3, 4.6, K.l)), lit(0.9, y=8.6, c=K.w)]

    def cargo(K, s):
        return [box(s * 0.8, s * 0.44, s * 0.8, c=K.c), cyl(s * 0.24, s * 0.1, y=s * 0.44, c=K.a, seg=8)]

    def sheet(K, w, d):
        return [box(w, 0.8, d, y=-0.4, c=K.c), box(w * 0.86, 0.9, d * 0.8, y=-0.3, c=K.b), cyl(min(w, d) * 0.2, 0.8, y=0.5, c=K.a, seg=8)]

    def lamp(K, h):
        return [box(5, 1.6, 5, c=K.b), cyl(1.1, h * 0.86, c=K.l, seg=8), box(7, 1, 1, y=h * 0.8, c=K.c), both(sph(1.5, 3, h * 0.8 + 1.8, 0, K.g, 1, seg=8)), sph(1.6, y=h, c=K.a, seg=8)]

    def wall(K, l):
        return [box(l, 2.2, 5, c=K.b), box(l * 0.94, 3.4, 3, c=K.l), row(3, l * 0.38, lambda x, i: cyl(1.7, 5, x, 0, 0, K.a if i == 1 else K.c, seg=8))]
