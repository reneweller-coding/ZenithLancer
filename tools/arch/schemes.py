"""The functions: for every kind of building several ways of putting it together from a world's things (kit.py), so that the
same function in two worlds shares neither outline nor construction. `@way( "radar", ... )` adds a way to those functions'
pools; its name is what gen_architecture.py's picks call it. R: the radius the building has to fill (24, 30, 22 or 12)."""
from kit import *
from nature import grow

POOL = {}


def way(*functions):
    def add(fn):
        for f in functions: POOL.setdefault(f, {})[fn.__name__.strip("_")] = fn
        return fn
    return add


def spinning(parts, speed):
    return at(parts, group="spin", spin=speed)


def missile(K, r, l, c=None, tip=None, y=0):
    """A lying rocket, its nose to -z."""
    return [can(r, l * 0.66, y=y, z=l * 0.14, c=c or K.l, seg=10), con(r, l * 0.3, y=y, z=-l * 0.34, c=tip or K.a, r2=r * 0.2, seg=10), box(r * 3.4, r * 0.4, l * 0.15, y=y - r * 0.2, z=l * 0.4, c=K.d)]


def legs(K, n, r, r2, h, t=1.4, start=45, c=None):
    return around(n, 1, lambda x, z, a: beam(x * r, 0, z * r, x * r2, h, z * r2, t, c or K.l), start)


# ---------------------------------------------------------------------------------------------------- what turns and shoots
def cannon(K):
    return [box(8, 6, 10, z=2, c=K.c, t=0.15), con(3.2, 24, 0, 3.6, -11, K.d, r2=2), tor(3, 1, 0, 3.6, -20, K.a, pitch=90, seg=8), both(can(1.4, 9, 4.6, 4, 0, K.l, seg=8)), box(5, 2, 5, y=6, z=3, c=K.b), lit(1, y=8.6, z=3, c=K.w)]


def lampgun(K):
    return [at(K.hut(5, 6)), con(3, 7, 0, 5, -7, K.l, r2=5), can(4.4, 0.8, 0, 5, -10.6, K.g, 0.9), both(tube(1.1, 13, 6, 3, -7, K.d)), both(box(2, 4, 6, 6, 1, 1, K.b))]


def mortar(K):
    return [cyl(6, 3, c=K.d, seg=8), can(4.4, 11, 0, 6.6, -2, K.c, pitch=52, seg=12), can(3.2, 1.4, 0, 11, -5.6, K.g, 0.6, pitch=52, seg=10), both(box(1.8, 9, 6, 5, 0, 1, K.l, t=0.3)), at(K.cargo(5), 7.5, 7), lit(1, y=8, z=5, c=K.w)]


def ember(K):
    return [cyl(6, 4, c=K.b, seg=8), both(beam(3, 4, 4, 6.6, 7, -6, 2.4, K.c)), both(beam(6.6, 7, -6, 2.6, 5.4, -15, 1.8, K.l)), sph(3, 0, 6, -9, K.g, 0.9), sph(2, 0, 6, 3, K.a, seg=8), box(1, 1, 9, 0, 5, -3, K.a)]


def emitter(K):
    return [at(K.tank(4.4), z=3), con(2.6, 22, 0, 5, -10, K.l, r2=0.5), tor(3.8, 0.9, 0, 5, -5, K.a, pitch=90, seg=8), tor(2.9, 0.8, 0, 5, -10, K.a, pitch=90, seg=8), sph(1.7, 0, 5, -16, K.g, 1, seg=8), both(box(1.4, 3, 7, 5, 2, 2, K.d))]


def sporegun(K):
    return [sph(0, y=4, z=3, c=K.c, rx=6.4, ry=5.4, rz=7.4), con(4, 13, 0, 5, -8, K.b, r2=2.4), tor(2.8, 1, 0, 5, -14, K.a, pitch=90, seg=8), sph(2, 0, 5, -14.4, K.g, 0.9, seg=8), both(sph(2.6, 5.4, 6, 4, K.l, seg=8)), sph(2.4, 0, 9, 6, K.a, seg=8)]


def sealgun(K):
    return [cyl(6.6, 5, c=K.c), cyl(4.6, 1, y=5, c=K.b), cyl(2.6, 1.6, y=6, c=K.a, seg=8), row(3, 3.6, lambda x, i: tube(1.3, 16 if i == 1 else 12, x, 3.4, -11 if i == 1 else -9, K.d)), box(9, 4, 3, z=-6, y=1.4, c=K.l), lit(1, y=8.2, c=K.w)]


def dockcannon(K):
    return [box(14, 7, 12, z=3, c=K.c, t=0.2), tube(2.6, 24, 4, 4, -12, K.d, m=1), both(box(3, 4, 7, 4, 2.4, -7, K.a)), box(5, 3, 6, y=7, z=4, c=K.l), at(K.cargo(6), -9, 8), lit(1.1, y=10.8, z=4, c=K.w)]


HEADS = dict(flak=lambda K: K.gun(), lampgun=lampgun, cannon=cannon, mortar=mortar, ember=ember, emitter=emitter, sporegun=sporegun, sealgun=sealgun, dockcannon=dockcannon)
GUNS = tuple(HEADS)


@way(*GUNS)
def seat(K, R, H):
    return [K.base(R * 0.8), around(4, R * 0.86, lambda x, z, a: at(K.cargo(5), x, z, rot=a), 45), K.head(H, 3)]


@way(*GUNS)
def pit(K, R, H):
    return [cyl(R * 0.7, 0.8, c=K.d), K.rim(R * 0.86), K.head(H, 1)]


@way(*GUNS)
def balcony(K, R, H):
    return [cyl(R * 0.4, 14, c=K.c), cyl(R * 0.66, 2, y=13, c=K.d, seg=9), at(K.hut(R * 0.3, 10), R * 0.5, R * 0.62), at(K.arm(R * 0.9), -R * 0.4, R * 0.5, 5, rot=-50), K.head(H, 15)]


@way(*GUNS)
def rails(K, R, H):
    return [both(box(1.6, 1.2, R * 2.1, R * 0.36, 0, 0, K.l)), row(5, R * 0.42, lambda z, i: box(R * 1.1, 0.8, 2.2, 0, 0, z, K.b)), box(R * 0.9, 5, R * 0.8, y=1.4, c=K.c), at(K.cargo(9), 0, R * 0.76, 1.4), K.head(H, 6.4)]


@way(*GUNS)
def crab(K, R, H):
    return [around(6, 1, lambda x, z, a: [beam(x * 6, 7, z * 6, x * R * 0.66, 9, z * R * 0.66, 2.2, K.c), beam(x * R * 0.66, 9, z * R * 0.66, x * R * 0.96, 0, z * R * 0.96, 1.6, K.l)], 30), cyl(7, 4, y=5, c=K.d, seg=8), at(K.cargo(6), 0, R * 0.7), K.head(H, 8)]


@way(*GUNS)
def walls(K, R, H):
    return [at(K.wall(R * 1.3), 0, -R * 0.8), at(K.wall(R * 1.1), R * 0.84, R * 0.06, rot=90), at(K.wall(R * 1.1), -R * 0.84, R * 0.06, rot=-90), at(K.cargo(8), R * 0.4, R * 0.76, rot=20), cyl(R * 0.46, 2, c=K.d, seg=8), K.head(H, 2)]


@way(*GUNS)
def pillbox(K, R, H):
    return [K.hut(R * 0.78, 9), at(K.house(R * 0.6, R * 0.7, 6), -R * 0.72, R * 0.5, rot=30), K.head(H, 9)]


@way(*GUNS)
def trestle(K, R, H):
    return [at(K.hut(R * 0.34, 9), -R * 0.66), at(K.hut(R * 0.34, 9), R * 0.66), at(K.arm(R * 1.2), y=8), at(K.arm(R * 1.2), y=8, z=5), at(K.lamp(9), R * 0.3, R * 0.76), K.head(H, 9)]


@way(*GUNS)
def crossing(K, R, H):
    return [at(K.arm(R * 1.9), y=3, rot=45), at(K.arm(R * 1.9), y=3, rot=-45), around(4, R * 0.86, lambda x, z, a: cyl(R * 0.16, 2, x, 0, z, K.b, seg=8), 45), cyl(R * 0.4, 5, c=K.c, seg=8), K.head(H, 5)]


@way(*GUNS)
def depot(K, R, H):
    return [at(K.house(R * 1.5, R * 0.62, 10), 0, R * 0.62), at(K.base(R * 0.5), 0, -R * 0.24), K.head(H, 3.4)]


# ---------------------------------------------------------------------------------------------------- rocket stands
RACKS = ("rockets",)


@way("rockets")
def boxrack(K, R, H=None):
    return [K.base(R * 0.8), K.head([box(20, 9, 15, y=1, c=K.c), row(2, 10, lambda x, i: row(2, 1, lambda q, j: can(2.6, 1.6, x + (j - 0.5) * 4.6, 5.4, -8, K.w, seg=8))), box(20.6, 1.4, 3, y=10, z=-4, c=K.a), box(20.6, 1.4, 3, y=10, z=4, c=K.l), box(8, 4, 6, z=9, c=K.d)], 3), at(K.lamp(9), R * 0.7, R * 0.7)]


@way("rockets")
def twinrail(K, R, H=None):
    return [K.hut(R * 0.42, 9), around(3, R * 0.8, lambda x, z, a: at(K.cargo(7), x, z, rot=a), 60), K.head([box(18, 2.4, 6, c=K.d), at(missile(K, 2.4, 26), 7, -2, 4), at(missile(K, 2.4, 26), -7, -2, 4), at(K.sheet(9, 7), 0, 3, 5)], 9)]


@way("rockets")
def quad(K, R, H=None):
    return [at(K.arm(R * 1.8), y=3), at(K.arm(R * 1.8), y=3, rot=90), K.head([box(24, 3, 5, z=2, c=K.c), row(4, 6.4, lambda x, i: at(missile(K, 1.8, 20, K.l if i % 2 else K.b), x, -2, 4.6)), at(K.hut(4, 6), 0, 8)], 5)]


@way("rockets")
def pods(K, R, H=None):
    return [K.rim(R * 0.86), cyl(R * 0.5, 3, c=K.d, seg=8), K.head([both(can(5, 18, 8.4, 6, -1, K.c, seg=8)), both(can(3.6, 1, 8.4, 6, -10.4, K.w, 0.5, seg=8)), both(tor(5.2, 0.8, 8.4, 6, 4, K.a, pitch=90, seg=8)), box(8, 6, 9, y=2, c=K.b), box(4, 2, 5, y=8, z=1, c=K.l), lit(1, y=10.6, c=K.w)], 2)]


@way("rockets")
def wagon(K, R, H=None):
    return [both(box(1.6, 1.2, R * 2, R * 0.4, 0, 0, K.l)), row(4, R * 0.5, lambda z, i: box(R * 1.2, 0.8, 2.4, 0, 0, z, K.d)), box(R, 4, R * 1.1, y=1.4, z=2, c=K.b), at(K.cargo(R * 0.34), -R * 0.7, R * 0.7), at(K.hut(R * 0.24, 7), R * 0.72, R * 0.66), K.head([row(3, 5.4, lambda x, i: at(missile(K, 2.1, 24), x, -1, 3)), box(18, 2, 2, y=1, z=5, c=K.c), box(18, 2, 2, y=1, z=-3, c=K.c)], 6)]


@way("rockets")
def fan(K, R, H=None):
    return [K.base(R * 0.6), at(K.wall(R * 1.3), 0, R * 0.8), K.head([cyl(6, 4, c=K.c, seg=8), row(5, 1, lambda q, i: at(missile(K, 1.5, 15), y=5.4, x=math.sin(math.radians(q * 24)) * 13, z=-math.cos(math.radians(q * 24)) * 13 + 3, rot=q * 24)), at(K.cargo(6), 0, 3, 4)], 3)]


@way("rockets")
def revetment(K, R, H=None):
    return [at(K.wall(R * 1.2), 0, R * 0.8), at(K.wall(R * 1.2), R * 0.8, 0, rot=90), at(K.wall(R * 1.2), -R * 0.8, 0, rot=90), K.head([box(12, 5, 12, z=3, c=K.d), at(missile(K, 3.2, 32), 0, -3, 7), both(box(1.6, 6, 8, 5, 3, 3, K.l))], 1)]


# ---------------------------------------------------------------------------------------------------- launch stands
PADS = ("launchpad", "cradle", "hatchery")


@way(*PADS)
def gantry(K, R, H=None):
    return [K.base(R * 0.84), at(K.mast(26), R * 0.62, R * 0.62), K.head([box(7, 3, 26, c=K.d), at(missile(K, 3.4, 36), 0, -1, 6), row(2, 14, lambda z, i: box(11, 5, 2, 0, 2, z, K.c))], 4)]


@way(*PADS)
def pit_doors(K, R, H=None):
    return [cyl(R * 0.66, 0.8, c=K.d), K.rim(R * 0.72), at(K.sheet(R * 0.42, R * 1.1), R * 0.88, 0, 5, rot=0), at(K.sheet(R * 0.42, R * 1.1), -R * 0.88, 0, 5), K.head([cyl(5, 2, c=K.b, seg=8), at(missile(K, 4, 30, K.c), 0, -1, 6), tor(5.6, 0.9, 0, 6, 5, K.l, pitch=90)], 1)]


@way(*PADS)
def ramp(K, R, H=None):
    return [at(K.house(R * 1.1, R * 0.6, 9), 0, R * 0.62), K.head([both(beam(3.4, 2, 12, 3.4, 12, -20, 1.8, K.l)), row(4, 7, lambda z, i: box(8.4, 1.2, 1.4, 0, 5.4 - z * 0.3, z - 3, K.d)), at([copy(p, pitch=p[1].get("pitch", 0) + 17) for p in missile(K, 2.8, 28)], 0, -2, 11)], 2), at(K.cargo(7), -R * 0.76, -R * 0.3)]


@way(*PADS)
def tripod_stand(K, R, H=None):
    return [legs(K, 3, R * 0.94, 5, 10, 2, 60), around(3, R * 0.9, lambda x, z, a: cyl(3, 1.6, x, 0, z, K.d, seg=8), 60), cyl(6, 2.4, y=8, c=K.c, seg=8), K.head([at(missile(K, 3, 34), 0, -2, 5), at(K.sheet(12, 9), 0, 6, 9.4), both(box(1.4, 6, 4, 4, 0, 4, K.b))], 10)]


@way(*PADS)
def clamps(K, R, H=None):
    return [at(K.tank(6), R * 0.66, R * 0.5), at(K.tank(6), -R * 0.66, R * 0.5), box(R * 1.1, 1.6, R * 1.5, c=K.d), K.head([at(missile(K, 3.6, 38), 0, 0, 6), row(3, 9, lambda z, i: tor(5, 1.1, 0, 6, z + 2, K.a if i == 1 else K.c, pitch=90, seg=8)), box(3, 5, 26, c=K.b)], 1.6)]


@way(*PADS)
def catapult(K, R, H=None):
    return [at(K.wall(R * 1.1), R * 0.7, 0, rot=90), at(K.wall(R * 1.1), -R * 0.7, 0, rot=90), K.head([box(5, 3, 42, c=K.c), box(1.4, 1, 40, y=3, c=K.g, e=0.35), hul(16, 5, 4, 0, 6, 6, K.l, shape="cigar"), leaf(10, 9, 4, 1.4, 6, 7, K.a, sweep=5, m=1), box(1, 4, 4, 0, 6, 12, K.d)], 1.4)]


@way(*PADS)
def tubes(K, R, H=None):
    return [at(K.house(R * 1.2, R * 0.5, 8), 0, R * 0.7), cyl(R * 0.56, 2, z=-3, c=K.d), K.head([row(3, 6.6, lambda x, i: can(3, 22, x, 4, -4, K.b if i % 2 else K.c, seg=10)), row(3, 6.6, lambda x, i: con(2.4, 6, x, 4, -17, K.a, r2=0.6)), box(22, 1.6, 3, y=6.4, z=2, c=K.l), box(22, 1.6, 3, y=6.4, z=-9, c=K.l)], 2)]


@way(*PADS)
def lift(K, R, H=None):
    return [box(R * 1.5, 1.6, R * 1.5, c=K.d), around(4, R * 0.98, lambda x, z, a: at(K.lamp(10), x * 0.92, z * 0.92, rot=a), 45), at(K.wall(R * 1.2), 0, R * 0.84), K.head([box(20, 1.4, 20, c=K.b), at(missile(K, 2.6, 26), 5.4, -2, 4.4), at(missile(K, 2.6, 26), -5.4, -2, 4.4), box(4, 5, 14, y=1.4, z=2, c=K.c), lit(1, y=7.4, z=5, c=K.w)], 1.6)]


@way(*PADS)
def spread(K, R, H=None):
    return [K.rim(R * 0.9), at(K.base(R * 0.62)), K.head([row(3, 1, lambda q, i: at(missile(K, 2.4, 24), x=math.sin(math.radians(q * 22)) * 14, z=-math.cos(math.radians(q * 22)) * 14 + 8, y=5, rot=q * 22)), at(K.cargo(9), 0, 7, 1), box(14, 3, 3, z=-1, y=1, c=K.c)], 3)]


# ---------------------------------------------------------------------------------------------------- ears and eyes
@way("radar", "uplink")
def turning_dish(K, R):
    return [K.base(R * 0.7), at(K.hut(R * 0.28, 9), R * 0.6, R * 0.56), cyl(3, 9, y=3, c=K.d, seg=8), spinning(at(K.dish(R * 0.66), y=20), 30)]


@way("radar")
def bar(K, R):
    return [K.house(R * 1.1, R * 1.0, 12), cyl(2.4, 9, y=11, c=K.d, seg=8), spinning([at(K.arm(R * 1.84), y=22), both(box(R * 0.5, 6, 1.4, R * 0.62, 20, -2.4, K.a)), sph(2.4, y=24, c=K.w, seg=8)], 45)]


@way("radar")
def pyramid(K, R):
    return [cyl(R * 1.14, 17, c=K.c, seg=4, rot=45, r2=R * 0.4), around(4, R * 0.56, lambda x, z, a: beam(x * 0.62, 15, z * 0.62, x * 1.36, 3.4, z * 1.36, 5, K.b)), at(K.cargo(8), 0, 0, 17), K.top(27)]


@way("radar")
def ring_array(K, R):
    return [around(10, R * 0.9, lambda x, z, a: [cyl(0.9, 14, x, 0, z, K.l, seg=5), box(5.4, 1, 1, x, 13, z, K.a if int(a) % 72 else K.w, rot=a)]), tor(R * 0.9, 0.6, y=7, c=K.d), K.hut(R * 0.42, 12)]


@way("radar")
def horn_ear(K, R):
    return [at(K.base(R * 0.56), 0, R * 0.36), con(R * 0.2, R * 1.2, 0, 13, -R * 0.1, K.c, r2=R * 0.56, seg=10), can(R * 0.46, 1, 0, 13, -R * 0.7, K.d, seg=10), at(K.house(R * 0.8, R * 0.62, 10), 0, R * 0.62, 3), both(beam(R * 0.7, 0, -R * 0.4, R * 0.34, 13, -R * 0.4, 2, K.l)), lit(1.3, y=24, z=-R * 0.5, c=K.w)]


@way("radar")
def radome(K, R):
    return [K.rim(R * 0.88), sph(0, y=9, c=mix(K.l, K.c, 0.4), rx=R * 0.64, ry=R * 0.62), tor(R * 0.645, 0.8, y=9, c=K.a), tor(R * 0.645, 0.6, y=9, c=K.d, pitch=90, rot=30), tor(R * 0.645, 0.6, y=9, c=K.d, pitch=90, rot=120), lit(1.4, y=R * 0.62 + 10, c=K.w)]


@way("radar", "uplink")
def trough(K, R):
    return [row(3, R * 0.62, lambda x, i: box(R * 0.6, 1.2, R * 1.5, x, 11 + (4 if i != 1 else 0), 0, [K.l, K.c, K.l][i], roll=[-26, 0, 26][i])), at(K.arm(R * 1.5), y=22, rot=90), both(beam(0, 0, R * 0.7, 0, 22, R * 0.7, 1.8, K.d)), beam(0, 0, -R * 0.7, 0, 22, -R * 0.7, 1.8, K.d), at(K.hut(R * 0.26, 8), R * 0.78, R * 0.7), at(K.hut(R * 0.26, 8), -R * 0.78, -R * 0.7)]


@way("radar", "uplink")
def twins(K, R):
    return [at(K.arm(R * 1.5), y=10), at(K.dish(R * 0.46), R * 0.52, -R * 0.2, 18), at(K.dish(R * 0.46), -R * 0.52, -R * 0.2, 18), at(K.house(R * 1.2, R * 0.6, 11), 0, R * 0.56), both(cyl(1.8, 16, R * 0.52, 0, -R * 0.2, K.d, seg=6))]


@way("radar")
def fence(K, R):
    return [around(5, R * 0.84, lambda x, z, a: [box(R * 0.52, 15, 1.6, x, 1, z, K.c, rot=a, pitch=14), box(R * 0.4, 1, 1, x * 1.06, 12, z * 1.06, K.g, 0.6, rot=a)], -84, 168), at(K.hut(R * 0.36, 12), 0, R * 0.2), at(K.mast(26), R * 0.4, R * 0.7), at(K.cargo(8), -R * 0.5, R * 0.7)]


@way("radar", "uplink")
def four_ears(K, R):
    return [at(K.arm(R * 1.5), y=6, rot=45), at(K.arm(R * 1.5), y=6, rot=-45), around(4, R * 0.7, lambda x, z, a: at(K.dish(R * 0.32), x, z, 13), 45), K.mast(32)]


@way("dish", "uplink")
def bowl(K, R):
    return [K.base(R * 0.62), cyl(R * 0.2, 6, y=3, c=K.d, seg=8), at(K.dish(R * 0.86), y=R * 0.56 + 6)]


@way("dish")
def valley_bowl(K, R):
    return [tor(R * 0.86, R * 0.1, y=R * 0.12, c=K.c), cyl(R * 0.8, R * 0.1, c=K.b, r2=R * 0.74), cyl(R * 0.4, R * 0.12, c=K.l), beam(R * 0.8, 0, 0, 0, R * 0.7, 0, R * 0.1, K.d), at(K.hut(R * 0.24, R * 0.3), 0, 0, R * 0.7), around(3, R * 0.9, lambda x, z, a: at(K.lamp(R * 0.3), x, z), 60)]


@way("dish")
def roof_ear(K, R):
    return [K.house(R * 1.5, R * 1.2, R * 0.5), at(K.dish(R * 0.56), R * 0.2, -R * 0.1, R * 0.95), cyl(R * 0.09, R * 0.7, R * 0.2, 0, -R * 0.1, K.d, seg=6)]


@way("dish")
def track_ear(K, R):
    return [tor(R * 0.9, R * 0.05, y=0.6, c=K.l), tor(R * 0.7, R * 0.05, y=0.6, c=K.d), at(K.arm(R * 1.7), y=R * 0.16, rot=30), at(K.dish(R * 0.62), 0, 0, R * 0.62), around(2, R * 0.8, lambda x, z, a: at(K.cargo(R * 0.3), x, z), 120)]


@way("dish")
def two_ears(K, R):
    return [at(K.dish(R * 0.6), -R * 0.32, R * 0.24, R * 0.55), at(K.dish(R * 0.4), R * 0.52, -R * 0.42, R * 0.4), at(K.hut(R * 0.3, R * 0.36), R * 0.5, R * 0.5), at(K.arm(R * 1.1), 0, 0, R * 0.12, rot=-42)]


@way("antennas", "mast")
def three_masts(K, R):
    return [at(K.mast(R * 1.6), -R * 0.5, R * 0.3), at(K.mast(R * 1.2), R * 0.56, R * 0.4), at(K.mast(R * 0.9), R * 0.1, -R * 0.62), at(K.hut(R * 0.3, 8), -R * 0.3, -R * 0.4), beam(-R * 0.5, 2, R * 0.3, R * 0.56, 2, R * 0.4, 1, K.d)]


@way("antennas")
def washing_line(K, R):
    return [row(3, R * 0.86, lambda x, i: at(K.mast(R * 1.1), x, 0)), both(beam(0, R * 0.9, 1.6, R * 0.86, R * 0.9, 1.6, 0.7, K.a)), both(beam(0, R * 0.62, -1.6, R * 0.86, R * 0.62, -1.6, 0.7, K.l)), at(K.house(R * 0.9, R * 0.5, 9), 0, R * 0.62), at(K.cargo(8), R * 0.6, -R * 0.5)]


@way("antennas", "mast")
def guyed(K, R):
    return [K.mast(R * 1.8), around(4, R * 0.92, lambda x, z, a: [beam(x, 0.6, z, x * 0.06, R * 1.2, z * 0.06, 0.6, K.a), box(3.4, 2.4, 3.4, x, 0, z, K.d, rot=a)], 45), at(K.base(R * 0.4))]


@way("antennas")
def fishbone(K, R):
    return [K.base(R * 0.36), cyl(2.6, 12, c=K.c, seg=8), box(2, 2, R * 1.9, y=13, c=K.l), row(8, R * 0.24, lambda z, i: box(R * (1.5 - i * 0.15), 1, 1.2, 0, 15, -z, K.a if i % 2 else K.b)), at(K.hut(R * 0.28, 8), R * 0.66, R * 0.62), lit(1.2, y=16, z=-R * 0.94, c=K.w)]


@way("antennas")
def five_ring(K, R):
    return [tor(R * 0.76, 0.8, y=1, c=K.d), around(5, R * 0.76, lambda x, z, a: at(K.mast(R * 0.9), x, z, rot=a)), K.hut(R * 0.3, 9)]


@way("antennas", "mast")
def coils(K, R):
    return [K.base(R * 0.7), cyl(1.8, R * 1.5, c=K.d, seg=8), row(5, R * 0.26, lambda y, i: tor(R * (0.62 - i * 0.1), 1.1, 0, R * 0.6 + y, 0, K.a if i % 2 else K.l)), K.top(R * 1.56), at(K.cargo(7), R * 0.76, R * 0.5)]


@way("antennas")
def curtain(K, R):
    return [at(K.mast(R * 1.1), -R * 0.84), at(K.mast(R * 1.1), R * 0.84), row(4, R * 0.2, lambda z, i: box(R * 1.6, 0.8, 0.8, 0, R * 0.55, z * 0.8, K.l)), row(6, R * 0.28, lambda x, i: box(0.8, 0.8, R * 0.7, x, R * 0.58, 0, K.a)), at(K.hut(R * 0.3, 8), 0, R * 0.68), at(K.hut(R * 0.22, 7), 0, -R * 0.68)]


@way("antennas")
def reeds(K, R):
    return [box(R * 1.3, 2.4, R * 1.3, c=K.b, rot=45), row(3, R * 0.5, lambda x, i: row(3, R * 0.5, lambda z, j: [cyl(0.9, 10 + (i * 5 + j * 7) % 16, x, 2, z, K.l, seg=5), cyl(2.4, 0.8, x, 12 + (i * 5 + j * 7) % 16, z, K.a if (i + j) % 2 else K.c, seg=8)])), at(K.lamp(10), 0, R * 0.86)]


@way("antennas")
def leaning(K, R):
    return [around(5, 1, lambda x, z, a: [beam(x * R * 0.24, 2, z * R * 0.24, x * R * 0.92, R * 0.9, z * R * 0.92, 1.4, K.l), sph(1.8, x * R * 0.94, R * 0.93, z * R * 0.94, K.g if a else K.w, 0.9, seg=8)], 0), K.hut(R * 0.44, 10)]


# ---------------------------------------------------------------------------------------------------- masts and pylons
MASTS = ("lattice_tower", "relaypylon")


@way(*MASTS)
def one_mast(K, R):
    return [K.base(R * 0.72), at(K.mast(R * 1.9), y=2), around(3, R * 0.76, lambda x, z, a: at(K.cargo(7), x, z, rot=a), 20)]


@way(*MASTS)
def two_masts(K, R):
    return [at(K.mast(R * 1.6), -R * 0.6, 0), at(K.mast(R * 1.6), R * 0.6, 0), at(K.arm(R * 1.5), y=R * 1.0), at(K.arm(R * 1.2), y=R * 0.5), at(K.hut(R * 0.32, 9), 0, R * 0.5), at(K.base(R * 0.34), 0, -R * 0.5)]


@way(*MASTS)
def three_legs(K, R):
    return [legs(K, 3, R * 0.94, R * 0.2, R * 1.1, 2.2, 0), around(3, R * 0.52, lambda x, z, a: box(R * 0.9, 1.4, 1.4, x * 0.56, R * 0.55, z * 0.56, K.d, rot=a), 180), cyl(R * 0.36, 2.4, y=R * 1.1, c=K.c, seg=8), at(K.dish(R * 0.34), 0, 0, R * 1.1 + 9), K.top(R * 1.1 + 14)]


@way(*MASTS)
def four_legs(K, R):
    return [legs(K, 4, R * 1.02, 2.4, R * 1.5, 2, 45), box(R * 0.8, 1.2, R * 0.8, y=R * 0.7, c=K.d), at(K.hut(R * 0.3, R * 0.4), y=R * 1.1), at(K.cargo(R * 0.36), R * 0.66, 0), K.top(R * 1.9 + 1)]


@way(*MASTS)
def crows_nest(K, R):
    return [cyl(R * 0.17, R * 1.1, c=K.c, seg=8), at(K.hut(R * 0.42, 9), y=R * 1.1), around(3, R * 0.6, lambda x, z, a: [beam(x * 1.4, 0, z * 1.4, x * 0.3, R * 0.8, z * 0.3, 1.4, K.l), at(K.lamp(9), x * 1.44, z * 1.44)], 0), at(K.arm(R * 0.9), R * 0.4, R * 0.24, R * 0.9, rot=30)]


@way(*MASTS)
def gallows(K, R):
    return [at(K.mast(R * 1.7), 0, R * 0.5), at(K.arm(R * 1.5), 0, -R * 0.12, R * 1.2, rot=90), cyl(0.6, R * 0.8, 0, R * 0.4, -R * 0.7, K.d, seg=5), at(K.cargo(10), 0, -R * 0.7, 4, rot=15), at(K.base(R * 0.4), 0, R * 0.5), at(K.house(R * 0.7, R * 0.5, 9), -R * 0.6, -R * 0.1, rot=90)]


@way(*MASTS)
def three_storeys(K, R):
    return [at(K.hut(R * 0.62, 12)), at(K.hut(R * 0.42, 10), y=12, rot=30), at(K.hut(R * 0.26, 9), y=22, rot=60), cyl(0.9, 16, y=30, c=K.l, seg=6), K.top(47), around(4, R * 0.86, lambda x, z, a: at(K.lamp(8), x, z), 45)]


@way(*MASTS)
def three_arms(K, R):
    return [cyl(3, R * 1.7, c=K.c, seg=8, r2=1.6), at(K.arm(R * 1.8), y=R * 0.7), at(K.arm(R * 1.4), y=R * 1.1, rot=60), at(K.arm(R), y=R * 1.5, rot=120), at(K.base(R * 0.42)), K.top(R * 1.7 + 1)]


@way(*MASTS)
def stayed_rim(K, R):
    return [K.rim(R * 0.86), at(K.mast(R * 1.5)), legs(K, 5, R * 0.82, 0.5, R * 1.2, 0.7, 36, K.a)]


# ---------------------------------------------------------------------------------------------------- where people live
@way("habitat")
def corner(K, R):
    return [at(K.house(R * 1.7, R * 0.66, 12), 0, -R * 0.52), at(K.house(R * 0.66, R * 1.1, 12), -R * 0.52, R * 0.42), at(K.hut(R * 0.32, 10), R * 0.44, R * 0.44), at(K.lamp(10), R * 0.1, R * 0.12)]


@way("habitat")
def horseshoe(K, R):
    return [at(K.house(R * 0.5, R * 1.3, 11), -R * 0.68, 0), at(K.house(R * 0.5, R * 1.3, 11), R * 0.68, 0, rot=180), at(K.house(R * 0.8, R * 0.5, 16), 0, R * 0.62), at(K.tank(R * 0.2), 0, -R * 0.1), at(K.lamp(9), 0, -R * 0.62)]


@way("habitat")
def court(K, R):
    return [around(4, R * 0.62, lambda x, z, a: at(K.house(R * 0.62, R * 0.6, 11), x, z, rot=a), 45), at(K.base(R * 0.3)), at(K.mast(28), 0, 0, 2)]


@way("habitat")
def terrace_row(K, R):
    return [at(K.house(R * 0.54, R * 1.4, 11), -R * 0.62, R * 0.14), at(K.house(R * 0.54, R * 1.5, 14), 0, -R * 0.08), at(K.house(R * 0.54, R * 1.3, 11), R * 0.62, R * 0.2), at(K.cargo(9), R * 0.6, -R * 0.68), at(K.lamp(10), -R * 0.6, -R * 0.78)]


@way("habitat")
def star_house(K, R):
    return [around(3, R * 0.56, lambda x, z, a: at(K.house(R * 0.54, R * 0.84, 11), x, z, rot=a)), at(K.hut(R * 0.36, 17)), at(K.cargo(8), R * 0.5, R * 0.1 - R * 0.6)]


@way("habitat")
def stacked(K, R):
    return [K.house(R * 1.5, R * 1.24, 12), at(K.house(R * 0.76, R * 0.7, 9), -R * 0.2, R * 0.08, 13, rot=90), at(K.mast(24), R * 0.72, R * 0.56), at(K.hut(R * 0.24, 8), R * 0.6, -R * 0.78), at(K.arm(R * 0.7), R * 0.5, -R * 0.1, 15, rot=70)]


@way("habitat")
def hut_ring(K, R):
    return [around(6, R * 0.72, lambda x, z, a: at(K.hut(R * 0.27, 10), x, z, rot=a), 0), at(K.tank(R * 0.24)), tor(R * 0.72, 1.4, y=1, c=K.d)]


@way("habitat")
def tee(K, R):
    return [at(K.house(R * 0.62, R * 1.8, 12), -R * 0.34, 0), at(K.house(R * 0.9, R * 0.56, 11), R * 0.44, R * 0.26), at(K.dish(R * 0.26), R * 0.6, -R * 0.46, 12), cyl(1.4, 10, R * 0.6, 0, -R * 0.46, K.d, seg=6), at(K.cargo(8), R * 0.3, R * 0.8)]


@way("habitat")
def family_of_huts(K, R):
    return [at(K.hut(R * 0.5, 15), -R * 0.2, R * 0.2), at(K.hut(R * 0.32, 10), R * 0.6, R * 0.4), at(K.hut(R * 0.32, 10), R * 0.36, -R * 0.52), at(K.hut(R * 0.24, 8), -R * 0.54, -R * 0.6), at(K.arm(R * 0.8), R * 0.2, R * 0.3, 4, rot=14), at(K.arm(R * 0.8), R * 0.1, -R * 0.2, 4, rot=-50), at(K.lamp(9), -R * 0.8, R * 0.6)]


@way("habitat")
def street(K, R):
    return [at(K.house(R * 0.66, R * 0.74, 11), -R * 0.5, -R * 0.5), at(K.house(R * 0.66, R * 0.74, 14), R * 0.5, -R * 0.4, rot=180), at(K.house(R * 0.66, R * 0.74, 14), -R * 0.5, R * 0.42), at(K.house(R * 0.66, R * 0.74, 10), R * 0.5, R * 0.5, rot=180), at(K.lamp(9), 0, -R * 0.2), at(K.lamp(9), 0, R * 0.6)]


@way("warehouse")
def long_shed(K, R):
    return [K.house(R * 1.1, R * 1.76, 15), row(3, R * 0.5, lambda z, i: at(K.cargo(9), R * 0.76, z, rot=i * 24)), at(K.lamp(10), -R * 0.72, -R * 0.5)]


@way("warehouse")
def two_sheds(K, R):
    return [at(K.house(R * 0.68, R * 1.5, 13), -R * 0.6, 0), at(K.house(R * 0.68, R * 1.5, 13), R * 0.6, 0, rot=180), at(K.sheet(R * 0.6, R * 0.8), 0, R * 0.2, 15), at(K.cargo(10), 0, -R * 0.5)]


@way("warehouse")
def crane_hall(K, R):
    return [at(K.house(R * 1.8, R * 0.98, 13), 0, R * 0.3), at(K.arm(R * 1.7), 0, -R * 0.5, 18), both(cyl(2, 18, R * 0.78, 0, -R * 0.5, K.d, seg=6)), at(K.cargo(10), R * 0.24, -R * 0.5), at(K.cargo(8), -R * 0.36, -R * 0.62, rot=30)]


@way("warehouse")
def bays(K, R):
    return [at(K.house(R * 1.7, R * 0.8, 15), 0, R * 0.4), row(3, R * 0.56, lambda x, i: [at(K.sheet(R * 0.42, R * 0.4), x, -R * 0.24, 9), at(K.cargo(9), x, -R * 0.56, rot=i * 10 - 10)]), at(K.wall(R * 1.2), 0, -R * 0.88)]


@way("warehouse")
def stepped_sheds(K, R):
    return [at(K.house(R * 0.62, R * 1.1, 10), -R * 0.66, R * 0.3), at(K.house(R * 0.62, R * 1.3, 15), 0, 0), at(K.house(R * 0.62, R * 1.1, 20), R * 0.66, -R * 0.3), at(K.cargo(9), -R * 0.62, -R * 0.56), at(K.cargo(9), R * 0.62, R * 0.62, rot=35)]


@way("warehouse")
def store_and_yard(K, R):
    return [at(K.house(R * 0.98, R * 0.98, 18), -R * 0.38, R * 0.36), at(K.wall(R * 0.9), R * 0.4, -R * 0.84), at(K.wall(R * 0.9), R * 0.86, -R * 0.36, rot=90), row(2, R * 0.42, lambda x, i: row(2, R * 0.42, lambda z, j: at(K.cargo(9), R * 0.42 + x, -R * 0.36 + z, rot=(i + j) * 14))), at(K.mast(24), -R * 0.6, -R * 0.56)]


# ---------------------------------------------------------------------------------------------------- vessels
@way("domes3")
def three_vessels(K, R):
    return [at(K.tank(R * 0.42), -R * 0.42, R * 0.2), at(K.tank(R * 0.34), R * 0.52, R * 0.4), at(K.tank(R * 0.28), R * 0.3, -R * 0.56), at(K.arm(R * 0.9), 0, R * 0.3, 5, rot=8), at(K.cargo(7), -R * 0.4, -R * 0.66)]


@way("domes3")
def four_vessels(K, R):
    return [around(4, R * 0.66, lambda x, z, a: at(K.tank(R * 0.3), x, z), 45), at(K.base(R * 0.34)), at(K.mast(20), y=2)]


@way("domes3")
def mother(K, R):
    return [at(K.tank(R * 0.56), 0, R * 0.2), around(3, R * 0.8, lambda x, z, a: at(K.hut(R * 0.24, 8), x, z + R * 0.12, rot=a), -56, 112), at(K.arm(R * 1.4), 0, -R * 0.36, 4)]


@way("domes3")
def in_line(K, R):
    return [row(3, R * 0.68, lambda z, i: at(K.tank(R * 0.3), -R * 0.16, z)), at(K.arm(R * 1.7), R * 0.36, 0, 9, rot=90), at(K.house(R * 0.44, R * 0.9, 9), R * 0.72, 0)]


@way("domes3")
def roofed(K, R):
    return [at(K.tank(R * 0.3), -R * 0.52, -R * 0.1), at(K.tank(R * 0.3), R * 0.52, -R * 0.1), at(K.tank(R * 0.3), 0, R * 0.52), at(K.sheet(R * 0.9, R * 0.8), 0, 0, R * 0.8), legs(K, 4, R * 0.5, R * 0.5, R * 0.8, 1.4, 45), at(K.wall(R * 1.1), 0, -R * 0.8)]


@way("domes3")
def crescent_of_huts(K, R):
    return [around(5, R * 0.72, lambda x, z, a: at(K.hut(R * 0.26, 10), x, z, rot=a), -110, 220), at(K.tank(R * 0.28), 0, R * 0.14), at(K.lamp(10), 0, R * 0.8)]


@way("domes3")
def penned(K, R):
    return [K.rim(R * 0.9), at(K.tank(R * 0.36), -R * 0.3, -R * 0.2), at(K.tank(R * 0.28), R * 0.36, R * 0.28), at(K.cargo(8), -R * 0.24, R * 0.48)]


@way("supply")
def dome_and_goods(K, R):
    return [at(K.tank(R * 0.54), -R * 0.2, R * 0.2), at(K.cargo(11), R * 0.6, -R * 0.3), at(K.cargo(9), R * 0.2, -R * 0.7, rot=30), at(K.lamp(10), R * 0.66, R * 0.5)]


@way("supply")
def fenced_store(K, R):
    return [K.rim(R * 0.9), at(K.house(R * 0.8, R * 0.8, 11), 0, R * 0.1), at(K.cargo(8), 0, -R * 0.62)]


@way("supply")
def hut_on_base(K, R):
    return [K.base(R * 0.86), at(K.hut(R * 0.5, 12), y=2.4), around(4, R * 0.78, lambda x, z, a: at(K.cargo(7), x, z, 1.6), 45)]


@way("supply")
def pair_and_arm(K, R):
    return [at(K.tank(R * 0.4), -R * 0.46, 0), at(K.house(R * 0.7, R * 1.1, 11), R * 0.46, 0), at(K.arm(R * 0.8), 0, 0, 13), at(K.cargo(8), -R * 0.4, R * 0.7), at(K.wall(R * 0.7), -R * 0.4, -R * 0.74)]


@way("supply")
def shade_over_goods(K, R):
    return [at(K.sheet(R * 1.2, R * 1.0), 0, 0, 14), legs(K, 4, R * 0.76, R * 0.76, 13, 1.4, 45), row(3, R * 0.6, lambda x, i: at(K.cargo(9), x, -R * 0.7, rot=i * 20)), at(K.hut(R * 0.3, 9), 0, R * 0.68)]


@way("silos3")
def three_in_row(K, R):
    return [row(3, R * 0.62, lambda x, i: at(K.tank(R * 0.29), x, 0, 8)), row(3, R * 0.62, lambda x, i: cyl(R * 0.2, 8, x, 0, 0, K.d, seg=8)), at(K.arm(R * 1.7), 0, 0, 27), at(K.house(R * 1.1, R * 0.4, 9), 0, R * 0.6), at(K.cargo(9), 0, -R * 0.56)]


@way("silos3")
def silo_cluster(K, R):
    return [around(3, R * 0.5, lambda x, z, a: at(K.tank(R * 0.4), x, z, 4)), cyl(R * 0.2, 34, c=K.d, seg=8), K.top(35), at(K.hut(R * 0.26, 9), 0, R * 0.86)]


@way("silos3")
def silo_battery(K, R):
    return [row(2, R * 0.72, lambda x, i: row(2, R * 0.72, lambda z, j: at(K.tank(R * 0.31), x, z, 2))), at(K.arm(R * 1.2), 0, 0, 20, rot=45), at(K.arm(R * 1.2), 0, 0, 20, rot=-45), at(K.lamp(12), 0, -R * 0.9)]


@way("silos3")
def sunk_silos(K, R):
    return [box(R * 1.5, 2, R * 1.2, c=K.d), row(3, R * 0.5, lambda x, i: at(K.base(R * 0.24), x, -R * 0.24, 1)), row(2, R * 0.6, lambda x, i: at(K.base(R * 0.24), x, R * 0.3, 1)), at(K.wall(R * 1.3), 0, R * 0.76), at(K.mast(26), R * 0.8, -R * 0.3), at(K.hut(R * 0.22, 8), -R * 0.86, 0)]


@way("silos3")
def silo_tower(K, R):
    return [at(K.tank(R * 0.44), -R * 0.36, 0, 2), at(K.tank(R * 0.34), R * 0.3, -R * 0.46, 2), at(K.house(R * 0.6, R * 0.8, 24), R * 0.46, R * 0.32), at(K.arm(R * 1.0), 0, R * 0.1, 27, rot=10), at(K.cargo(9), -R * 0.36, -R * 0.74)]


@way("silos3")
def silo_wheel(K, R):
    return [around(6, R * 0.7, lambda x, z, a: at(K.tank(R * 0.24), x, z)), at(K.hut(R * 0.3, 18)), around(3, R * 0.4, lambda x, z, a: beam(0, 14, 0, x * 1.6, 9, z * 1.6, 1.8, K.l))]


@way("watertank", "tank")
def on_legs(K, R):
    return [legs(K, 4, R * 0.9, R * 0.4, 13, 2, 45), at(K.tank(R * 0.56), y=12), at(K.hut(R * 0.24, 8), R * 0.76, 0), cyl(1.4, 12, c=K.d, seg=6)]


@way("watertank")
def with_pump(K, R):
    return [at(K.tank(R * 0.6), -R * 0.3, R * 0.14), at(K.house(R * 0.6, R * 0.8, 9), R * 0.6, 0), at(K.arm(R * 0.7), R * 0.2, -R * 0.4, 3, rot=20), at(K.lamp(9), -R * 0.5, -R * 0.78)]


@way("watertank", "tank")
def two_tanks(K, R):
    return [at(K.tank(R * 0.42), -R * 0.48, -R * 0.1, 3), at(K.tank(R * 0.42), R * 0.48, R * 0.1, 3), at(K.arm(R * 1.0), 0, 0, 16, rot=12), at(K.base(R * 0.36), 0, R * 0.62), at(K.cargo(7), 0, -R * 0.66)]


@way("watertank")
def fenced_tank(K, R):
    return [K.rim(R * 0.88), at(K.tank(R * 0.5), 0, 0, 6), cyl(R * 0.3, 6, c=K.d, seg=8)]


@way("watertank")
def stacked_tanks(K, R):
    return [K.base(R * 0.8), at(K.tank(R * 0.5), y=3), at(K.tank(R * 0.32), y=3 + R * 0.75), at(K.arm(R * 0.9), R * 0.4, 0, 7), around(2, R * 0.8, lambda x, z, a: at(K.cargo(7), x, z), 30)]


@way("watertank")
def tank_row(K, R):
    return [at(K.arm(R * 1.9), 0, -R * 0.24, 5), at(K.arm(R * 1.9), 0, R * 0.24, 5), row(3, R * 0.62, lambda x, i: at(K.tank(R * 0.27), x, 0, 8)), at(K.hut(R * 0.26, 8), -R * 0.5, R * 0.68), at(K.wall(R * 0.9), R * 0.3, -R * 0.7)]


@way("watertank")
def tank_tower(K, R):
    return [at(K.hut(R * 0.5, 14), 0, 0), at(K.tank(R * 0.42), y=15), around(3, R * 0.7, lambda x, z, a: [beam(x * 1.3, 0, z * 1.3, x * 0.4, 15, z * 0.4, 1.8, K.d)], 30)]


@way("gastanks")
def gas_trio(K, R):
    return [around(3, R * 0.52, lambda x, z, a: at(K.tank(R * 0.36), x, z)), tor(R * 0.86, 1.2, y=2, c=K.a), at(K.mast(20), 0, 0)]


@way("gastanks")
def gas_sausage(K, R):
    return [row(3, R * 0.56, lambda x, i: [can(R * 0.24, R * 1.3, x, R * 0.28, 0, [K.c, K.l, K.b][i]), sph(R * 0.24, x, R * 0.28, -R * 0.65, [K.c, K.l, K.b][i]), sph(R * 0.24, x, R * 0.28, R * 0.65, [K.c, K.l, K.b][i])]), at(K.arm(R * 1.6), 0, R * 0.2, R * 0.6), at(K.lamp(10), R * 0.84, -R * 0.5)]


@way("gastanks")
def gas_and_shed(K, R):
    return [at(K.tank(R * 0.46), -R * 0.4, -R * 0.28), at(K.tank(R * 0.3), R * 0.46, -R * 0.42), at(K.house(R * 1.3, R * 0.5, 9), 0, R * 0.58), at(K.arm(R * 0.7), 0, -R * 0.4, 9)]


@way("gastanks")
def gas_ring(K, R):
    return [around(5, R * 0.68, lambda x, z, a: at(K.tank(R * 0.24), x, z, rot=a)), at(K.dish(R * 0.3), y=14), cyl(R * 0.14, 12, c=K.d, seg=8)]


@way("fuelcells")
def cells_block(K, R):
    return [box(R * 1.4, 3, R * 1.1, c=K.d), row(2, R * 0.62, lambda x, i: at(K.tank(R * 0.3), x, -R * 0.24, 3)), row(3, R * 0.44, lambda x, i: cyl(R * 0.17, 6, x, 3, R * 0.32, K.l if i % 2 else K.b, seg=8)), both(box(1.2, 2, R * 1.2, R * 0.72, 3, 0, K.a)), lit(1, y=5, c=K.g)]


@way("fuelcells")
def cells_wheel(K, R):
    return [at(K.base(R * 0.5)), around(6, R * 0.66, lambda x, z, a: [can(R * 0.17, R * 0.5, x, R * 0.2, z, K.l if int(a) % 120 else K.a, rot=a, seg=8)]), cyl(R * 0.2, 5, c=K.g, e=0.7, seg=8)]


@way("fuelcells")
def cells_lying(K, R):
    return [row(2, R * 0.5, lambda z, i: [can(R * 0.22, R * 1.3, 0, R * 0.24, z - R * 0.3, [K.b, K.l][i], rot=90, seg=8), lit(0.9, R * 0.5, R * 0.5, z - R * 0.3, K.g)]), at(K.hut(R * 0.36, R * 0.6), -R * 0.3, R * 0.56), at(K.cargo(R * 0.5), R * 0.44, R * 0.56)]


@way("fuelcells")
def cells_goods(K, R):
    return [at(K.cargo(R * 0.7), -R * 0.4, -R * 0.3), at(K.cargo(R * 0.7), R * 0.44, -R * 0.1, rot=90), at(K.cargo(R * 0.6), -R * 0.1, R * 0.52, rot=30), lit(1.2, 0, 4, 0, K.g)]


@way("fuelcells")
def cells_sheet(K, R):
    return [at(K.sheet(R * 1.1, R * 1.0), 0, 0, 7), both(cyl(R * 0.2, 9, R * 0.66, 0, R * 0.2, K.a, seg=8)), box(R * 0.9, 6, R * 0.7, c=K.d), lit(1.1, 0, 9, -R * 0.3, K.g)]


@way("drums")
def drums_heap(K, R):
    r = R * 0.2
    return [row(3, r * 2.1, lambda x, i: cyl(r, r * 1.9, x, 0, r, [K.b, K.l, K.b][i])), at(K.tank(R * 0.34), -R * 0.3, -R * 0.5), at(K.cargo(R * 0.5), R * 0.4, -R * 0.44, rot=20), can(r, r * 2, r * 3.4, r, -r * 0.4, K.a, rot=30)]


@way("drums")
def drums_vessels(K, R):
    return [at(K.tank(R * 0.34), -R * 0.42, -R * 0.2), at(K.tank(R * 0.28), R * 0.34, -R * 0.44), at(K.tank(R * 0.3), R * 0.3, R * 0.4), at(K.cargo(R * 0.36), -R * 0.36, R * 0.56)]


@way("drums")
def drums_racked(K, R):
    r = R * 0.19
    return [row(4, r * 2.2, lambda x, i: can(r, R * 1.2, x, r, 0, [K.b, K.l, K.a, K.c][i])), row(3, r * 2.2, lambda x, i: can(r, R * 1.1, x, r * 2.7, 0, [K.l, K.b, K.l][i])), at(K.wall(R * 1.5), 0, R * 0.78)]


@way("drums")
def drums_pen(K, R):
    return [at(K.wall(R * 1.3), 0, -R * 0.72), at(K.wall(R * 1.1), R * 0.74, 0, rot=90), around(4, R * 0.34, lambda x, z, a: cyl(R * 0.21, R * 0.36, x - R * 0.12, 0, z + R * 0.12, K.b if int(a) % 180 else K.a, seg=8)), at(K.cargo(R * 0.4), -R * 0.66, -R * 0.2)]


@way("drums")
def drums_goods(K, R):
    return [around(5, R * 0.6, lambda x, z, a: at(K.cargo(R * 0.44), x, z, rot=a), 12), at(K.cargo(R * 0.5), y=2)]


# ---------------------------------------------------------------------------------------------------- standing things
def _shaft(K, h, w):
    return [box(w, h, w, c=K.c, t=0.5), box(w * 1.3, 1.2, w * 1.3, y=h * 0.35, c=K.a)]


@way("obelisk")
def needle(K, R):
    return [K.base(R * 0.8), box(R * 0.46, R * 1.6, R * 0.46, y=2, c=K.c, t=0.62), row(3, R * 0.4, lambda y, i: box(R * (0.42 - i * 0.07), 1.4, R * (0.42 - i * 0.07), 0, R * 0.7 + y, 0, K.a)), lit(2, y=R * 1.68, c=K.g), around(4, R * 0.84, lambda x, z, a: at(K.lamp(8), x, z))]


@way("obelisk")
def three_blades(K, R):
    return [around(3, R * 0.5, lambda x, z, a: box(R * 0.5, R * 1.3, 3, x, 0, z, K.c if a else K.l, rot=a, pitch=16, t=0.4)), cyl(R * 0.36, 3, c=K.d), sph(R * 0.16, y=R * 0.6, c=K.g, e=0.9), at(K.rim(R * 0.86))]


@way("obelisk")
def halo(K, R):
    return [at(K.tank(R * 0.34)), cyl(R * 0.13, R * 1.4, c=K.l, seg=8, r2=1), tor(R * 0.72, 1.6, y=R * 0.9, c=K.a), around(3, R * 0.36, lambda x, z, a: beam(x * 2, R * 0.9, z * 2, 0, R * 0.8, 0, 1.2, K.d)), around(3, R * 0.8, lambda x, z, a: at(K.cargo(7), x, z, rot=a), 60), lit(1.6, y=R * 1.42, c=K.g)]


@way("obelisk")
def two_slabs(K, R):
    return [K.base(R * 0.62), both(box(R * 0.24, R * 1.3, R * 0.9, R * 0.22, 2, 0, K.c, t=0.2)), box(R * 0.12, R * 1.1, R * 0.7, y=2, c=K.g, e=0.55), at(K.wall(R * 1.1), 0, R * 0.8), at(K.wall(R * 1.1), 0, -R * 0.8, rot=180)]


@way("obelisk")
def twisted(K, R):
    return [row(5, 1, lambda q, i: box(R * (1.1 - i * 0.15), R * 0.24, R * (1.1 - i * 0.15), 0, i * R * 0.24, 0, [K.d, K.c, K.b][i % 3], rot=i * 15)), at(K.hut(R * 0.22, R * 0.3), y=R * 1.2), around(4, R * 0.88, lambda x, z, a: at(K.lamp(8), x, z))]


@way("obelisk")
def stone_circle(K, R):
    return [around(8, R * 0.82, lambda x, z, a: box(R * 0.24, R * (0.3 + (int(a) % 5) * 0.1), R * 0.16, x, 0, z, K.c if int(a) % 90 else K.l, rot=a, t=0.2)), at(K.base(R * 0.5)), cyl(R * 0.17, R * 1.2, y=2, c=K.b, seg=6, r2=R * 0.06), lit(1.8, y=R * 1.26, c=K.g)]


@way("obelisk")
def balanced(K, R):
    return [cyl(R * 0.7, R * 0.5, c=K.c, r2=R * 0.2, seg=8), sph(R * 0.36, y=R * 0.8, c=K.b), tor(R * 0.38, 1, y=R * 0.8, c=K.a), box(1.2, 1, R * 0.4, y=R * 1.14, c=K.g, e=0.7), around(4, R * 0.84, lambda x, z, a: at(K.cargo(7), x, z, rot=a), 45)]


@way("obelisk")
def shrinking_spiral(K, R):
    return [around(9, 1, lambda x, z, a: box(R * 0.2, R * (0.2 + a / 360), R * 0.2, x * R * (0.9 - a / 720), 0, z * R * (0.9 - a / 720), K.a if int(a) % 120 == 0 else K.c, rot=a, t=0.3)), at(K.mast(R * 1.4))]


@way("obelisk")
def pillar_court(K, R):
    return [K.rim(R * 0.88), at(K.hut(R * 0.36, 12)), box(R * 0.24, R * 1.2, R * 0.24, y=8, c=K.l, t=0.7), lit(1.8, y=R * 1.2 + 9, c=K.g)]


@way("orbs")
def orbs_ring(K, R):
    return [tor(R * 0.72, 1.6, y=3, c=K.d), around(6, R * 0.72, lambda x, z, a: sph(R * 0.19, x, 7, z, K.b if int(a) % 120 else K.a)), at(K.tank(R * 0.32))]


@way("orbs")
def orbs_rack(K, R):
    return [at(K.arm(R * 1.8), 0, -R * 0.4, 4), at(K.arm(R * 1.8), 0, R * 0.4, 4), row(3, R * 0.62, lambda x, i: row(2, R * 0.8, lambda z, j: sph(R * 0.24, x, 10, z, [K.c, K.b, K.l][(i + j) % 3]))), lit(1.6, y=5, c=K.g), at(K.mast(22), 0, 0)]


@way("orbs")
def orbs_scale(K, R):
    return [cyl(R * 0.2, 20, c=K.c, seg=8), at(K.arm(R * 1.4), y=20), sph(R * 0.36, -R * 0.62, 13, 0, K.b), sph(R * 0.26, R * 0.66, 15, 0, K.a), at(K.base(R * 0.5)), at(K.hut(R * 0.24, 8), 0, R * 0.78), at(K.hut(R * 0.24, 8), 0, -R * 0.78)]


@way("orbs")
def orbs_planets(K, R):
    return [sph(R * 0.3, y=9, c=K.g, e=0.35), spinning([sph(R * 0.17, R * 0.76, 9, 0, K.a), sph(R * 0.13, -R * 0.6, 9, R * 0.3, K.b), sph(R * 0.1, -R * 0.1, 9, -R * 0.52, K.l), box(R * 1.3, 1, 1, y=8.4, c=K.d), beam(0, 9, 0, -R * 0.1, 9, -R * 0.5, 1, K.d)], 24), cyl(R * 0.4, 3, c=K.d), K.rim(R * 0.92)]


@way("orbs")
def orbs_nest(K, R):
    return [K.base(R * 0.86), around(3, R * 0.36, lambda x, z, a: sph(R * 0.3, x, R * 0.36, z, [K.c, K.b, K.l][int(a) // 120])), sph(R * 0.24, y=R * 0.78, c=K.a), around(3, R * 0.86, lambda x, z, a: at(K.lamp(8), x, z), 60)]


@way("shell")
def shell_spiral(K, R):
    return [around(8, 1, lambda x, z, a: at(grow(K, R * (0.36 - a / 1700)), x * R * (0.74 - a / 640), z * R * (0.74 - a / 640), a / 60, rot=a)), sph(R * 0.13, y=R * 0.6, c=K.g, e=0.8, seg=8)]


@way("shell")
def shell_plates(K, R):
    return [row(6, 1, lambda q, i: dom(R * (0.86 - i * 0.12), 0, i * R * 0.09, (i - 2) * R * 0.09, [K.c, K.b][i % 2], ry=R * 0.24)), box(R * 0.4, 1.4, 1.6, 0, R * 0.2, -R * 0.8, K.g, 0.7), at(K.cargo(8), R * 0.76, R * 0.5)]


@way("shell")
def shell_ribs(K, R):
    return [hul(R * 1.8, R * 0.6, R * 0.36, y=1.6, c=K.d, shape="cigar"), row(4, R * 0.46, lambda z, i: at(grow(K, R * (0.46 if i in (1, 2) else 0.32)), R * (0.08 - i % 2 * 0.16), z, R * 0.14, rot=i * 35)), both(row(3, R * 0.5, lambda z, i: beam(R * 0.16, R * 0.2, z, R * (0.8 if i == 1 else 0.6), 0, z + R * 0.16, R * 0.09, K.c if i % 2 else K.l))), lit(1.6, y=R * 0.3, z=-R * 0.86, c=K.g)]


@way("shell")
def shell_stair(K, R):
    return [around(8, 1, lambda x, z, a: box(R * 0.5, R * (0.1 + a / 560), R * 0.34, x * R * 0.56, 0, z * R * 0.56, K.c if int(a) % 90 else K.a, rot=a)), at(K.tank(R * 0.26), y=R * 0.2)]


@way("membrane")
def skin_tent(K, R):
    return [at(K.sheet(R * 1.6, R * 1.4), 0, 0, 12), legs(K, 4, R * 0.96, R * 0.6, 14, 1.6, 45), at(K.tank(R * 0.34)), lit(1.6, 0, 13.5, -R * 0.4, K.g)]


@way("membrane")
def skin_cells(K, R):
    return [around(5, R * 0.56, lambda x, z, a: [dom(R * 0.34, x, 0, z, K.c if int(a) % 144 else K.b, ry=R * 0.26), at(grow(K, R * 0.2), x, z, R * 0.24, rot=a)]), at(K.hut(R * 0.4, R * 0.4))]


@way("membrane")
def skin_drum(K, R):
    return [K.rim(R * 0.88), cyl(R * 0.7, 7, c=K.c), cyl(R * 0.6, 0.8, y=7, c=mix(K.g, K.d, 0.6), e=0.3), around(3, R * 0.3, lambda x, z, a: box(1.6, 1.4, R * 0.62, x, 7.4, z, K.l, rot=a)), sph(R * 0.12, y=8.6, c=K.a, seg=8)]


@way("membrane")
def skin_bubbles(K, R):
    return [at(K.tank(R * 0.44), -R * 0.36, R * 0.16), at(K.tank(R * 0.34), R * 0.4, -R * 0.26), at(K.tank(R * 0.24), R * 0.42, R * 0.52), at(K.tank(R * 0.22), -R * 0.3, -R * 0.66)]


@way("membrane")
def skin_fold(K, R):
    return [row(5, R * 0.34, lambda x, i: box(R * 0.36, 1.4, R * (1.3 + 0.5 * math.sin((i + 0.5) / 5 * math.pi)), x, 8, 0, K.c if i % 2 else K.b, roll=26 if i % 2 else -26)), at(K.arm(R * 1.8), 0, -R * 0.5, 14), at(K.arm(R * 1.8), 0, R * 0.5, 14), at(K.lamp(12), 0, -R * 0.94)]


@way("spinarms")
def spin_cross(K, R):
    return [K.base(R * 0.5), cyl(R * 0.14, 12, c=K.d, seg=8), spinning([at(K.arm(R * 1.86), y=15), at(K.arm(R * 1.86), y=15, rot=90), sph(R * 0.13, y=17, c=K.g, e=0.8, seg=8)], 40)]


@way("spinarms")
def spin_dishes(K, R):
    return [K.hut(R * 0.44, 10), spinning([around(3, R * 0.62, lambda x, z, a: [at(K.dish(R * 0.32), x, z, 18), beam(0, 14, 0, x, 14, z, 1.8, K.d)])], 30), K.rim(R * 0.94)]


@way("spinarms")
def spin_blades(K, R):
    return [at(K.tank(R * 0.34)), spinning(around(5, R * 0.56, lambda x, z, a: box(R * 0.2, 1.6, R * 0.72, x, 14, z, K.l if a else K.a, rot=a + 24)), 60), cyl(R * 0.1, 18, c=K.d, seg=8), K.top(19), tor(R * 0.92, 1.4, y=1.4, c=K.b)]


@way("spinarms")
def spin_carousel(K, R):
    return [cyl(R * 0.24, 14, c=K.c, seg=8), spinning([tor(R * 0.74, 1.4, y=15, c=K.a), around(6, R * 0.74, lambda x, z, a: at(K.cargo(R * 0.3), x, z, 10, rot=a)), around(3, R * 0.37, lambda x, z, a: box(1.4, 1.2, R * 0.74, x, 15, z, K.l, rot=a))], 24), at(K.base(R * 0.4))]


@way("spinarms")
def spin_sails(K, R):
    return [K.base(R * 0.62), cyl(R * 0.1, 16, c=K.d, seg=8), spinning(around(4, R * 0.54, lambda x, z, a: at(K.sheet(R * 0.44, R * 0.7), x, z, 16, rot=a), 45), 34), lit(1.6, y=18.6, c=K.g)]


@way("spinarms")
def spin_double(K, R):
    return [at(K.house(R * 1.0, R * 0.9, 9)), spinning([at(K.arm(R * 1.8), y=22), both(sph(R * 0.13, R * 0.88, 22, 0, K.a, seg=8)), at(K.arm(R * 1.1), y=17, rot=90)], 50), cyl(R * 0.08, 22, c=K.d, seg=6)]


# ---------------------------------------------------------------------------------------------------- landing places
def _floor(K, r, n=None):
    return cyl(r, 2.4, c=mix(K.d, K.c, 0.35), seg=n)


@way("helipad", "pad")
def ringed_pad(K, R):
    return [cyl(R * 0.94, 2, c=K.d), cyl(R * 0.8, 2.4, c=mix(K.d, K.c, 0.5)), tor(R * 0.56, 0.7, y=2.3, c=K.a), both(box(R * 0.1, 0.6, R * 0.6, R * 0.2, 2.4, 0, K.l)), box(R * 0.34, 0.6, R * 0.1, y=2.4, c=K.l), around(4, R * 0.86, lambda x, z, a: at(K.lamp(7), x, z), 45)]


@way("helipad", "pad")
def deck_on_legs(K, R):
    return [legs(K, 4, R * 0.8, R * 0.72, 10, 2, 45), box(R * 1.34, 1.8, R * 1.34, y=10, c=K.c), box(R * 1.1, 0.5, R * 1.1, y=11.8, c=K.d), box(R * 0.16, 0.5, R * 0.9, y=12.3, c=K.a, rot=45), box(R * 0.16, 0.5, R * 0.9, y=12.3, c=K.a, rot=-45), box(R * 0.34, 1.6, R * 0.7, 0, 5, R * 0.86, K.b, pitch=28), at(K.hut(R * 0.24, 9), R * 0.86, R * 0.4)]


@way("helipad")
def three_pads(K, R):
    return [around(3, R * 0.5, lambda x, z, a: [cyl(R * 0.44, 2.4, x, 0, z, [K.c, K.b, K.c][int(a) // 120]), tor(R * 0.32, 0.6, x, 2.3, z, K.a), lit(1, x, 3, z, K.g)]), at(K.mast(20), 0, 0), at(K.house(R * 0.6, R * 0.44, 8), 0, R * 0.8)]


@way("helipad", "pad")
def walled_pad(K, R):
    return [_floor(K, R * 0.74), around(5, R * 0.86, lambda x, z, a: at(K.wall(R * 0.5), x, z, rot=a), -100, 200), cyl(R * 0.3, 0.6, y=2.4, c=K.a), cyl(R * 0.22, 0.8, y=2.4, c=K.d), both(box(1.4, 0.6, R * 0.6, R * 0.44, 2.4, R * 0.1, K.l)), at(K.cargo(7), R * 0.62, R * 0.76), at(K.lamp(9), -R * 0.62, R * 0.76)]


@way("helipad")
def own_floor(K, R):
    return [K.base(R * 0.94), plt([(0, -R * 0.5), (R * 0.4, R * 0.3), (0, R * 0.1), (-R * 0.4, R * 0.3)], 0.8, y=3.8, c=K.a), around(6, R * 0.86, lambda x, z, a: lit(1.2, x, 3.6, z, K.g), 30), at(K.hut(R * 0.22, 8), R * 0.76, R * 0.62)]


@way("helipad")
def with_guest(K, R):
    return [_floor(K, R * 0.92, 8), tor(R * 0.72, 0.7, y=2.4, c=K.a, seg=8), hul(R * 0.94, R * 0.32, 5, 0, 6, 0, K.l, shape="tear"), box(R * 0.9, 1, R * 0.2, 0, 5.4, R * 0.06, K.b), both(box(R * 0.34, 0.8, R * 0.34, R * 0.46, 6, R * 0.06, K.d)), box(R * 0.3, 1, 2, 0, 6.4, R * 0.42, K.a), at(K.lamp(9), -R * 0.76, -R * 0.56), at(K.cargo(7), R * 0.78, R * 0.5)]


@way("helipad")
def split_doors(K, R):
    return [box(R * 1.6, 2, R * 1.3, c=K.d), both(box(R * 0.66, 1.4, R * 1.16, R * 0.38, 2, 0, K.c)), box(1.2, 1, R * 1.16, y=2, c=K.g, e=0.7), both(box(R * 0.4, 0.6, R * 0.14, R * 0.36, 3.4, -R * 0.4, K.a)), both(box(R * 0.4, 0.6, R * 0.14, R * 0.36, 3.4, R * 0.4, K.a)), at(K.arm(R * 1.4), 0, R * 0.82, 9), both(at(K.lamp(10), R * 0.84, -R * 0.76))]


@way("helipad")
def on_a_hub(K, R):
    return [at(K.arm(R * 1.7), 0, 0, 5, rot=30), at(K.arm(R * 1.7), 0, 0, 5, rot=90), at(K.arm(R * 1.7), 0, 0, 5, rot=150), cyl(R * 0.62, 1.8, y=6, c=K.c), tor(R * 0.5, 0.7, y=7.8, c=K.a), box(R * 0.5, 0.6, R * 0.1, y=7.8, c=K.l), box(R * 0.1, 0.6, R * 0.5, y=7.8, c=K.l)]


# ---------------------------------------------------------------------------------------------------- ships at rest
def _pad_marks(K, R):
    return [cyl(R * 0.9, 1.2, c=K.d), tor(R * 0.84, 0.6, y=1.2, c=K.a)]


@way("shuttle")
def delta(K, R):
    return [hul(R * 1.7, R * 0.4, 9, 0, 6, 0, K.l, shape="cigar"), leaf(R * 0.7, R * 1.1, R * 0.2, R * 0.12, 4.6, R * 0.24, K.c, sweep=R * 0.8, m=1), both(fin(8, R * 0.3, R * 0.14, R * 0.5, 5, R * 0.6, K.a, sweep=R * 0.14)), box(R * 0.24, 1.4, R * 0.2, y=10, z=-R * 0.5, c=K.g, e=0.35), at(K.cargo(8), R * 0.7, -R * 0.5)]


@way("shuttle")
def brick(K, R):
    return [_pad_marks(K, R), at(K.house(R * 0.8, R * 1.1, 10), 0, R * 0.14, 2), at(K.hut(R * 0.34, 8), 0, -R * 0.62, 2), both(can(R * 0.17, R * 0.6, R * 0.54, 6, R * 0.36, K.b)), at(K.cargo(R * 0.34), R * 0.7, -R * 0.4)]


@way("shuttle")
def saucer(K, R):
    return [legs(K, 3, R * 0.8, R * 0.5, 5, 1.8, 0), cyl(R * 0.62, 4, y=4, c=K.d, r2=R * 0.7), cyl(R * 0.7, 4, y=8, c=K.c, r2=R * 0.44), at(K.hut(R * 0.42, 8), y=11), around(5, R * 0.76, lambda x, z, a: at(K.cargo(R * 0.3), x, z, 5, rot=a))]


@way("shuttle")
def flying_wing(K, R):
    return [plt([(0, -R * 0.7), (R * 0.95, R * 0.4), (R * 0.8, R * 0.6), (R * 0.3, R * 0.36), (0, R * 0.56), (-R * 0.3, R * 0.36), (-R * 0.8, R * 0.6), (-R * 0.95, R * 0.4)], 4, y=6, c=K.c), hul(R * 0.9, R * 0.34, 7, 0, 8, -R * 0.12, K.l, shape="tear"), both(box(R * 0.5, 0.8, R * 0.08, R * 0.5, 8, R * 0.24, K.a, rot=40)), at(K.arm(R * 1.2), 0, R * 0.78, 5), at(K.lamp(10), R * 0.6, -R * 0.6)]


@way("shuttle")
def twin_hull(K, R):
    return [both(hul(R * 1.6, R * 0.3, 8, R * 0.62, 5, 0, K.c, shape="cigar")), box(R * 1.1, 2.4, R * 0.3, y=5, z=-R * 0.3, c=K.b), at(K.house(R * 0.8, R * 0.8, 8), 0, R * 0.2, 5), both(lit(1.1, R * 0.62, 9, -R * 0.5, K.g))]


@way("shuttle")
def tug(K, R):
    return [_pad_marks(K, R), at(K.cargo(R * 0.9), 0, R * 0.24, 3), hul(R * 0.7, R * 0.7, 10, 0, 7, -R * 0.42, K.l, shape="hammer"), both(can(R * 0.14, R * 1.3, R * 0.56, 5, R * 0.1, K.c, seg=8)), row(2, R * 0.8, lambda z, i: box(R * 1.2, 1.6, 2, 0, 5, z + R * 0.14, K.d)), box(R * 0.3, 1.2, R * 0.12, y=11, z=-R * 0.54, c=K.g, e=0.5)]


@way("shuttle")
def in_the_dock(K, R):
    return [at(K.wall(R * 1.5), R * 0.8, 0, rot=90), at(K.wall(R * 1.5), -R * 0.8, 0, rot=-90), hul(R * 1.6, R * 0.6, 10, 0, 6, 0, K.c, shape="hex"), box(R * 0.24, 1.6, R * 1.0, y=10.6, c=K.a), at(K.arm(R * 1.7), 0, R * 0.44, 15), box(R * 0.4, 1, R * 0.16, y=10.4, z=-R * 0.52, c=K.g, e=0.4)]


@way("drone")
def quad_rotor(K, R):
    return [box(R * 1.5, 1.2, 2, y=4, c=K.d, rot=45), box(R * 1.5, 1.2, 2, y=4, c=K.d, rot=-45), around(4, R * 0.7, lambda x, z, a: [tor(R * 0.26, 0.8, x, 5, z, K.l, seg=8), cyl(1, 1.6, x, 4, z, K.a, seg=6)], 45), at(K.cargo(R * 0.6), y=3)]


@way("drone")
def crawler(K, R):
    return [both(hul(R * 1.5, R * 0.34, 5, R * 0.5, 2.6, 0, K.d, round=3)), box(R * 0.8, 4, R * 1.1, y=3, c=K.c, t=0.2), at(K.dish(R * 0.3), 0, R * 0.2, 10), box(R * 0.5, 1, 1.4, y=6.4, z=-R * 0.36, c=K.g, e=0.8)]


@way("drone")
def disc_drone(K, R):
    return [K.hut(R * 0.62, 7), around(3, R * 0.76, lambda x, z, a: [beam(x, 0, z, x * 0.5, 4, z * 0.5, 1.2, K.l), cyl(R * 0.14, 1, x, 0, z, K.d, seg=6)], 60), lit(1.4, y=9, c=K.g)]


@way("drone")
def dart_drone(K, R):
    return [hul(R * 1.7, R * 0.3, 5, 0, 4, 0, K.l, shape="needle"), both(at(K.sheet(R * 0.66, R * 0.56), R * 0.5, R * 0.16, 3, rot=-20)), at(K.sheet(R * 0.6, R * 0.3), 0, R * 0.74, 4), at(K.hut(R * 0.24, 4), 0, -R * 0.1, 5), at(K.cargo(R * 0.4), R * 0.6, -R * 0.56)]


@way("drone")
def hauler_drone(K, R):
    return [both(box(R * 0.24, 3, R * 1.5, R * 0.56, 3, 0, K.b)), at(K.cargo(R * 0.8), 0, R * 0.1, 1), box(R * 1.3, 1.6, R * 0.2, y=6, z=-R * 0.5, c=K.l), both(cyl(R * 0.2, 1.2, R * 0.56, 6, R * 0.5, K.a, seg=8)), both(lit(1, R * 0.4, 8, -R * 0.52, K.g))]


@way("drone")
def ball_drone(K, R):
    return [sph(R * 0.42, y=R * 0.44, c=K.b), tor(R * 0.66, R * 0.09, y=R * 0.44, c=K.l), both(box(R * 0.34, 1.2, R * 0.5, R * 0.8, R * 0.4, 0, K.c)), box(R * 0.2, 1, R * 0.5, y=R * 0.84, z=-R * 0.1, c=K.g, e=0.8), at(K.cargo(R * 0.4), 0, R * 0.86)]


# ---------------------------------------------------------------------------------------------------- goods
@way("cratepile", "crates")
def pile_square(K, R):
    s = R * 0.46
    return [row(3, s * 1.1, lambda x, i: row(2, s * 1.2, lambda z, j: at(K.cargo(s), x, z, rot=((i * 7 + j * 5) % 5) * 4 - 8))), at(K.cargo(s), -s * 0.4, 0, s * 0.62, rot=14), at(K.cargo(s * 0.8), R * 0.2, R * 0.8, rot=40)]


@way("cratepile", "crates")
def pile_ring(K, R):
    return [around(6, R * 0.64, lambda x, z, a: at(K.cargo(R * (0.46 if int(a) % 120 else 0.34)), x, z, rot=a + 10)), at(K.cargo(R * 0.56), 0, 0, 2, rot=30)]


@way("cratepile", "crates")
def pile_under_net(K, R):
    return [at(K.sheet(R * 1.1, R * 0.9), -R * 0.2, R * 0.1, R * 0.5), at(K.cargo(R * 0.6), -R * 0.5, R * 0.1), at(K.cargo(R * 0.6), R * 0.06, R * 0.2, rot=20), at(K.cargo(R * 0.5), R * 0.66, -R * 0.4, rot=-25), at(K.cargo(R * 0.4), 0, -R * 0.7, rot=60), at(K.cargo(R * 0.4), R * 0.6, R * 0.5)]


@way("cratepile", "crates")
def pile_rows(K, R):
    return [row(3, R * 0.6, lambda z, i: row(3 if i != 1 else 2, R * 0.58, lambda x, j: at(K.cargo(R * 0.42), x, z, rot=90 if (i + j) % 2 else 0))), at(K.wall(R * 1.3), 0, R * 0.94)]


@way("cratepile")
def pile_and_crane(K, R):
    return [at(K.mast(R * 1.1), -R * 0.5, R * 0.5), at(K.arm(R * 1.5), R * 0.1, R * 0.06, R * 0.9, rot=-36), at(K.cargo(R * 0.6), R * 0.46, -R * 0.3), at(K.cargo(R * 0.5), -R * 0.16, -R * 0.4, rot=30), at(K.cargo(R * 0.5), R * 0.44, R * 0.44, rot=-20), at(K.cargo(R * 0.4), -R * 0.66, -R * 0.4)]


@way("cratepile")
def pile_wall(K, R):
    return [at(K.wall(R * 1.4), 0, -R * 0.66), at(K.wall(R * 1.0), -R * 0.74, 0, rot=90), at(K.cargo(R * 0.6), 0, -R * 0.1), at(K.cargo(R * 0.5), R * 0.5, R * 0.24, rot=45), at(K.cargo(R * 0.44), -R * 0.24, R * 0.5, rot=12), at(K.lamp(9), R * 0.74, -R * 0.5)]


@way("pallet")
def pallet_flat(K, R):
    return [row(4, R * 0.36, lambda x, i: box(R * 0.26, 1.2, R * 1.3, x, 1, 0, K.b)), at(K.cargo(R * 0.6), -R * 0.26, -R * 0.24, 2), at(K.cargo(R * 0.6), R * 0.3, R * 0.3, 2, rot=90)]


@way("pallet")
def pallet_stack(K, R):
    return [row(3, 1, lambda q, i: box(R * 1.1, 1.6, R * 0.9, 0, i * 2.4, 0, [K.b, K.l, K.c][i], rot=i * 11)), at(K.cargo(R * 0.5), 0, 0, 7.2, rot=30), at(K.cargo(R * 0.4), R * 0.76, R * 0.4)]


@way("pallet")
def pallet_sled(K, R):
    return [both(box(R * 0.14, 2, R * 1.7, R * 0.42, 0, 0, K.l)), row(3, R * 0.5, lambda z, i: box(R * 0.98, 1, R * 0.2, 0, 2, z, K.d)), at(K.cargo(R * 0.8), 0, R * 0.1, 2.6), box(R * 0.8, 3, 1.4, y=2, z=R * 0.76, c=K.a)]


@way("pallet")
def pallet_round(K, R):
    return [at(K.base(R * 0.8)), around(3, R * 0.36, lambda x, z, a: at(K.cargo(R * 0.46), x, z, 2.6, rot=a))]


@way("barrier")
def barrier_two(K, R):
    return [at(K.wall(R * 1.7), 0, -R * 0.3), at(K.wall(R * 1.3), R * 0.2, R * 0.4)]


@way("barrier")
def barrier_vee(K, R):
    return [at(K.wall(R * 1.1), -R * 0.42, 0, rot=-35), at(K.wall(R * 1.1), R * 0.42, 0, rot=35), at(K.lamp(7), 0, -R * 0.56)]


@way("barrier")
def barrier_teeth(K, R):
    return [row(4, R * 0.46, lambda x, i: box(R * 0.34, 5, R * 0.34, x, 0, (i % 2) * R * 0.5 - R * 0.25, K.c if i % 2 else K.l, rot=45, t=0.7)), box(R * 1.7, 1.4, R * 0.24, c=K.d), at(K.cargo(R * 0.4), R * 0.5, R * 0.6)]


@way("barrier")
def barrier_box(K, R):
    return [at(K.wall(R * 1.3), 0, -R * 0.56), at(K.wall(R * 0.9), R * 0.6, 0, rot=90), at(K.wall(R * 0.9), -R * 0.6, 0, rot=90)]


@way("barrier")
def barrier_hedgehogs(K, R):
    return [row(2, R * 0.9, lambda x, i: [beam(x - 3, 0, -3, x + 3, 6, 3, 1.4, K.l), beam(x + 3, 0, -3, x - 3, 6, 3, 1.4, K.c), beam(x, 0, 3.6, x, 6, -3.6, 1.4, K.a)]), at(K.wall(R * 1.1), 0, R * 0.5, rot=8), at(K.cargo(R * 0.36), 0, -R * 0.5)]


# ---------------------------------------------------------------------------------------------------- works
@way("conveyor")
def belt_long(K, R):
    return [box(R * 0.34, 3, R * 1.9, 0, 4, 0, K.d, pitch=6), both(box(1.4, 4.4, R * 1.9, R * 0.2, 4, 0, K.l, pitch=6)), row(4, R * 0.44, lambda z, i: at(K.cargo(R * 0.24), 0, z, 7 - z * 0.1, rot=i * 20)), at(K.hut(R * 0.36, 14), R * 0.5, -R * 0.62), at(K.hut(R * 0.28, 9), -R * 0.5, R * 0.66)]


@way("conveyor")
def belt_ell(K, R):
    return [box(R * 1.4, 3, R * 0.34, R * 0.1, 4, -R * 0.5, K.d), box(R * 0.34, 3, R * 1.1, -R * 0.56, 7, R * 0.24, K.d), box(R * 1.4, 1.2, 1.4, R * 0.1, 7, -R * 0.3, K.a), box(1.4, 1.2, R * 1.1, -R * 0.36, 10, R * 0.24, K.a), at(K.house(R * 0.8, R * 0.8, 12), R * 0.38, R * 0.4), row(3, R * 0.4, lambda x, i: at(K.cargo(R * 0.24), x + R * 0.2, -R * 0.5, 7, rot=i * 30))]


@way("conveyor")
def belt_two(K, R):
    return [both(box(R * 0.3, 3, R * 1.6, R * 0.44, 4, 0, K.d)), both(box(1.2, 1.4, R * 1.6, R * 0.62, 6.4, 0, K.b)), at(K.arm(R * 1.5), 0, -R * 0.3, 14), row(3, R * 0.5, lambda z, i: at(K.cargo(R * 0.24), R * 0.44, z, 7)), row(2, R * 0.6, lambda z, i: at(K.cargo(R * 0.24), -R * 0.44, z, 7, rot=45)), at(K.hut(R * 0.26, 10), 0, R * 0.7)]


@way("conveyor")
def belt_loop(K, R):
    return [tor(R * 0.66, R * 0.13, y=4, c=K.d), around(7, R * 0.66, lambda x, z, a: at(K.cargo(R * 0.24), x, z, 6.4, rot=a)), at(K.hut(R * 0.34, 13)), at(K.house(R * 0.5, R * 0.6, 9), R * 0.7, R * 0.6, rot=45)]


@way("conveyor")
def belt_steps(K, R):
    return [row(4, R * 0.44, lambda z, i: [box(R * 0.44, 2.4, R * 0.5, -R * 0.2, 13 - i * 3.4, z, K.d if i % 2 else K.b), box(R * 0.52, 1, 1.4, -R * 0.2, 15.6 - i * 3.4, z - R * 0.2, K.l)]), at(K.tank(R * 0.32), R * 0.5, -R * 0.4), at(K.cargo(R * 0.36), R * 0.46, R * 0.3), at(K.cargo(R * 0.36), -R * 0.2, R * 0.9, rot=20)]


@way("conveyor")
def belt_heap(K, R):
    return [box(R * 0.3, 2.4, R * 1.5, R * 0.2, 6, R * 0.1, K.d, rot=30, pitch=-14), con(R * 0.5, R * 0.6, -R * 0.36, R * 0.3, -R * 0.4, K.b, pitch=90, r2=1), both(beam(R * 0.3, 0, R * 0.4, R * 0.14, 8, R * 0.2, 1.8, K.l)), at(K.house(R * 0.7, R * 0.6, 11), -R * 0.4, R * 0.5), at(K.cargo(R * 0.34), R * 0.7, R * 0.5)]


@way("turbine")
def rotor_flat(K, R):
    return [K.base(R * 0.46), cyl(R * 0.09, 20, c=K.d, seg=8), spinning([around(3, R * 0.5, lambda x, z, a: box(R * 0.17, 1.2, R * 0.84, x, 21, z, K.l, rot=a, roll=14)), sph(R * 0.12, y=22, c=K.a, seg=8)], 80)]


@way("turbine")
def rotor_hoops(K, R):
    return [at(K.hut(R * 0.4, 9)), spinning([around(4, R * 0.7, lambda x, z, a: box(1.8, 16, R * 0.24, x, 8, z, K.c if int(a) % 180 else K.a, rot=a + 90)), box(R * 1.4, 1.4, 1.8, y=22, c=K.l), box(1.8, 1.4, R * 1.4, y=22, c=K.l)], 60), cyl(R * 0.07, 24, c=K.d, seg=6), K.top(26), tor(R * 0.92, 1, y=1, c=K.b)]


@way("turbine")
def rotor_twin(K, R):
    return [at(K.arm(R * 1.2), y=14), at(K.house(R * 0.6, R * 0.8, 10), 0, R * 0.2), both([tor(R * 0.4, 1.4, R * 0.56, 15, -R * 0.2, K.c), cyl(R * 0.1, 4, R * 0.56, 13, -R * 0.2, K.a, seg=8)]), both(around(4, R * 0.2, lambda x, z, a: box(R * 0.1, 1, R * 0.36, x + R * 0.56, 15, z - R * 0.2, K.l, rot=a))), both(cyl(1.8, 14, R * 0.56, 0, -R * 0.2, K.d, seg=6))]


@way("turbine")
def rotor_ducted(K, R):
    return [tor(R * 0.76, R * 0.1, y=12, c=K.c), legs(K, 4, R * 0.94, R * 0.76, 12, 2, 45), spinning(around(4, R * 0.42, lambda x, z, a: at(K.sheet(R * 0.26, R * 0.52), x, z, 12, rot=a)), 90), at(K.hut(R * 0.24, 14)), at(K.cargo(R * 0.36), R * 0.8, R * 0.8)]


@way("turbine")
def rotor_sails(K, R):
    return [K.hut(R * 0.46, 13), spinning(around(4, R * 0.56, lambda x, z, a: [at(K.sheet(R * 0.34, R * 0.6), x * 1.05 + z * 0.2, z * 1.05 - x * 0.2, 18, rot=a), beam(0, 17, 0, x * 1.7, 17, z * 1.7, 1.4, K.d)]), 45), lit(1.4, y=20, c=K.w)]


@way("turbine")
def rotor_field(K, R):
    return [around(3, R * 0.56, lambda x, z, a: [cyl(1.4, 14 + int(a) // 60, x, 0, z, K.d, seg=6), around(3, R * 0.18, lambda X, Z, A: box(R * 0.09, 1, R * 0.36, x + X, 15 + int(a) // 60, z + Z, K.l if A else K.a, rot=A), a / 3)]), at(K.hut(R * 0.26, 8)), at(K.arm(R * 0.9), R * 0.1, R * 0.5, 2, rot=30)]


@way("minehead")
def frame_and_shed(K, R):
    return [legs(K, 4, R * 0.62, 4, 30, 2.4, 45), tor(R * 0.2, 1.4, y=31, c=K.a, roll=90), cyl(R * 0.3, 1.4, c=K.d), at(K.house(R * 0.8, R * 0.7, 11), R * 0.46, R * 0.56), at(K.cargo(9), -R * 0.68, R * 0.5), at(K.arm(R * 0.9), -R * 0.3, -R * 0.6, 5, rot=20)]


@way("minehead")
def shaft_ring(K, R):
    return [at(K.rim(R * 0.56)), cyl(R * 0.44, 1, c=K.d), at(K.arm(R * 1.3), 0, 0, 22), both(cyl(2, 22, R * 0.6, 0, 0, K.l, seg=6)), at(K.house(R * 1.2, R * 0.46, 12), 0, R * 0.74), at(K.tank(R * 0.24), -R * 0.7, -R * 0.6), at(K.cargo(9), R * 0.6, -R * 0.66)]


@way("minehead")
def slope_shaft(K, R):
    return [box(R * 0.4, 3, R * 1.3, -R * 0.2, 8, 0, K.d, pitch=16), box(1.6, 5, R * 1.3, -R * 0.42, 8, 0, K.l, pitch=16), box(1.6, 5, R * 1.3, R * 0.02, 8, 0, K.l, pitch=16), at(K.house(R * 0.8, R * 0.6, 20), -R * 0.2, -R * 0.66), at(K.hut(R * 0.34, 10), R * 0.6, R * 0.3), at(K.cargo(9), R * 0.6, -R * 0.34), at(K.base(R * 0.26), -R * 0.2, R * 0.74)]


@way("minehead")
def drill_tower(K, R):
    return [K.base(R * 0.76), at(K.mast(44), y=2), con(R * 0.22, 14, 0, 10, 0, K.a, pitch=-90, r2=1), around(3, R * 0.78, lambda x, z, a: at(K.hut(R * 0.22, 9), x, z, rot=a), 60), at(K.arm(R * 0.8), R * 0.4, 0, 14)]


@way("oreheap")
def heaps(K, R):
    return [con(R * 0.52, R * 0.5, -R * 0.3, R * 0.25, R * 0.16, K.b, pitch=90, r2=1.4), con(R * 0.38, R * 0.36, R * 0.46, R * 0.18, -R * 0.24, K.c, pitch=90, r2=1.4), con(R * 0.28, R * 0.26, R * 0.3, R * 0.13, R * 0.56, K.d, pitch=90, r2=1), at(K.wall(R * 1.2), -R * 0.1, -R * 0.74)]


@way("oreheap")
def heap_pen(K, R):
    return [at(K.wall(R * 1.3), 0, R * 0.74), at(K.wall(R * 1.1), R * 0.76, 0, rot=90), at(K.wall(R * 1.1), -R * 0.76, 0, rot=90), sph(0, y=0, z=R * 0.06, c=K.b, rx=R * 0.56, ry=R * 0.4, rz=R * 0.5, noise=0.24, s="rock"), sph(0, -R * 0.24, 0, -R * 0.5, K.d, rx=R * 0.26, ry=R * 0.18, noise=0.24, s="rock")]


@way("oreheap")
def heap_hopper(K, R):
    return [at(K.tank(R * 0.4), -R * 0.36, -R * 0.24, 6), con(R * 0.44, R * 0.4, R * 0.4, R * 0.2, R * 0.3, K.b, pitch=90, r2=1.4), beam(-R * 0.36, 8, -R * 0.24, R * 0.4, 5, R * 0.3, 3, K.l), at(K.cargo(9), R * 0.56, -R * 0.56), at(K.hut(R * 0.22, 8), -R * 0.6, R * 0.56)]


@way("oreheap")
def heap_ring(K, R):
    return [around(6, R * 0.62, lambda x, z, a: sph(0, x, 0, z, [K.b, K.c, K.d][int(a) // 60 % 3], rx=R * 0.27, ry=R * (0.2 + int(a) % 7 * 0.02), rz=R * 0.22, rot=a, noise=0.24, s="rock")), at(K.arm(R * 1.5), 0, 0, 12, rot=30), at(K.base(R * 0.3))]


@way("pumpjack")
def nodding(K, R):
    return [box(R * 0.6, 2, R * 1.7, c=K.d), both(beam(R * 0.24, 0, R * 0.2, 1, 16, 0, 2, K.l)), beam(0, 14, R * 0.7, 0, 18, -R * 0.7, 3, K.a), hul(R * 0.4, R * 0.24, 6, 0, 17, -R * 0.74, K.c, shape="hammer"), at(K.cargo(9), 0, R * 0.7, 9), at(K.hut(R * 0.24, 8), R * 0.62, R * 0.4)]


@way("pumpjack")
def two_nodders(K, R):
    return [both([box(R * 0.3, 2, R * 1.4, R * 0.5, 0, 0, K.d), beam(R * 0.5, 10, R * 0.56, R * 0.5, 15, -R * 0.6, 2.4, K.c), cyl(1.6, 13, R * 0.5, 0, 0, K.l, seg=6), cyl(R * 0.17, 3, R * 0.5, 9, R * 0.54, K.a, seg=8)]), at(K.tank(R * 0.24), 0, R * 0.2), at(K.arm(R * 0.9), 0, -R * 0.2, 3)]


@way("pumpjack")
def pump_wheel(K, R):
    return [at(K.base(R * 0.4), 0, -R * 0.3), at(K.house(R * 0.9, R * 0.6, 9), 0, R * 0.54), tor(R * 0.36, 1.6, y=12, z=R * 0.0, c=K.a, roll=90), at(K.arm(R * 1.2), 0, -R * 0.1, 14, rot=90), cyl(1.8, 14, z=-R * 0.3, c=K.l, seg=6), at(K.tank(R * 0.2), -R * 0.7, -R * 0.4)]


@way("valve")
def valve_wheel(K, R):
    return [can(R * 0.2, R * 1.7, y=R * 0.26, c=K.b, rot=90, seg=8), both(at(K.cargo(R * 0.36), R * 0.72, -R * 0.3)), tor(R * 0.36, 1, y=R * 0.8, c=K.a, seg=8), box(R * 0.7, 1, 1.2, y=R * 0.78, c=K.a), at(K.hut(R * 0.3, R * 0.6), 0, R * 0.5)]


@way("valve")
def valve_stack(K, R):
    return [at(K.base(R * 0.6)), at(K.tank(R * 0.34), y=2), both(can(R * 0.13, R * 0.7, R * 0.6, 4, 0, K.l, rot=90, seg=8)), both(cyl(R * 0.2, 6, R * 0.8, 0, 0, K.a, seg=8))]


@way("valve")
def valve_three(K, R):
    return [at(K.arm(R * 1.7), 0, 0, 3), row(3, R * 0.6, lambda x, i: [cyl(R * 0.17, 7, x, 0, 0, K.c, seg=8), tor(R * 0.22, 0.8, x, 7.6, 0, [K.a, K.l, K.a][i], seg=8)]), at(K.cargo(R * 0.4), 0, R * 0.66)]


@way("greenhouse")
def green_rows(K, R):
    return [box(R * 1.5, 1.6, R * 1.6, c=K.d), row(3, R * 0.48, lambda x, i: [can(R * 0.21, R * 1.4, x, 1.6, 0, mix("#4c9a62", K.l, 0.3), 0.12, s="glass"), box(R * 0.44, 2, 1.6, x, 1.6, -R * 0.7, K.c)]), at(K.arm(R * 1.4), 0, R * 0.2, 9)]


@way("greenhouse")
def green_ring(K, R):
    return [K.rim(R * 0.88), around(5, R * 0.5, lambda x, z, a: sph(0, x, 3, z, mix("#4c9a62", K.b, 0.2 + (int(a) % 5) * 0.1), rx=R * 0.2, ry=5, rz=R * 0.26, rot=a)), dom(R * 0.3, y=2, c="#5f9a8a", ry=R * 0.3, e=0.12, s="glass"), lit(1.4, y=R * 0.36, c=K.g)]


@way("greenhouse")
def green_house(K, R):
    return [at(K.house(R * 0.7, R * 1.2, 11), -R * 0.5, 0), row(4, R * 0.36, lambda z, i: [box(R * 0.8, 2, R * 0.24, R * 0.44, 0, z, K.d), sph(0, R * 0.44, 3, z, "#4a8a50" if i % 2 else "#6a9a48", rx=R * 0.36, ry=3, rz=R * 0.1)]), at(K.lamp(12), R * 0.44, -R * 0.86)]


@way("greenhouse")
def green_sheets(K, R):
    return [row(2, R * 0.84, lambda z, i: at(K.sheet(R * 1.5, R * 0.6), 0, z, 11, rot=0)), row(5, R * 0.34, lambda x, i: sph(0, x, 4, 0, "#4a8a50" if i % 2 else "#6a9a48", rx=R * 0.15, ry=5, rz=R * 0.3)), legs(K, 4, R * 0.9, R * 0.86, 11, 1.4, 45), at(K.tank(R * 0.2), R * 0.86, 0)]


@way("watchtower", "tower")
def cabin_on_legs(K, R):
    return [legs(K, 4, R * 0.76, R * 0.34, 24, 2.2, 45), at(K.hut(R * 0.46, 11), y=24), box(R * 0.9, 1.4, R * 0.9, y=13, c=K.d), at(K.lamp(8), R * 0.76, -R * 0.6), at(K.cargo(8), -R * 0.6, R * 0.74)]


@way("watchtower", "tower")
def round_keep(K, R):
    return [cyl(R * 0.44, 24, c=K.c, r2=R * 0.36), at(K.rim(R * 0.4), y=24), cyl(R * 0.36, 1, y=24, c=K.d), at(K.mast(16), y=25), at(K.wall(R * 1.0), 0, -R * 0.8), at(K.wall(R * 1.0), R * 0.8, 0, rot=90), at(K.wall(R * 1.0), -R * 0.8, 0, rot=90)]


@way("watchtower")
def house_and_eye(K, R):
    return [at(K.house(R * 1.1, R * 0.8, 10), -R * 0.1, R * 0.44), cyl(R * 0.14, 26, R * 0.36, 0, -R * 0.36, K.l, seg=8), at(K.dish(R * 0.36), R * 0.36, -R * 0.36, 30), box(R * 0.6, 1.4, R * 0.6, R * 0.36, 17, -R * 0.36, K.d), at(K.lamp(9), -R * 0.6, -R * 0.56)]


@way("watchtower", "tower")
def outlook(K, R):
    return [at(K.base(R * 0.5), 0, R * 0.3), box(R * 0.3, 26, R * 0.3, z=R * 0.3, c=K.c, t=0.2), at(K.arm(R * 1.3), 0, -R * 0.1, 25, rot=90), at(K.hut(R * 0.34, 9), 0, -R * 0.56, 26), beam(0, 10, R * 0.2, 0, 24, -R * 0.4, 2, K.d), at(K.cargo(8), R * 0.6, R * 0.5), at(K.cargo(8), -R * 0.6, R * 0.6, rot=30)]


@way("watchtower", "tower")
def stepped_keep(K, R):
    return [box(R * 1.2, 9, R * 1.2, c=K.d, t=0.1), box(R * 0.84, 9, R * 0.84, y=9, c=K.c, rot=45, t=0.1), at(K.hut(R * 0.36, 10), y=18), around(4, R * 0.82, lambda x, z, a: at(K.lamp(8), x, z), 45)]


@way("weather")
def vanes(K, R):
    return [at(K.hut(R * 0.36, 10), -R * 0.4, R * 0.36), at(K.mast(30), R * 0.3, -R * 0.2), around(3, R * 0.2, lambda x, z, a: [beam(R * 0.3, 27, -R * 0.2, R * 0.3 + x * 1.6, 27, -R * 0.2 + z * 1.6, 1, K.d), sph(2.2, R * 0.3 + x * 1.7, 27, -R * 0.2 + z * 1.7, K.a, seg=8)]), at(K.sheet(R * 0.6, R * 0.5), -R * 0.4, -R * 0.56, 7), at(K.dish(R * 0.24), R * 0.56, R * 0.56, 9), cyl(1.2, 7, R * 0.56, 0, R * 0.56, K.d, seg=6)]


@way("weather")
def balloon(K, R):
    return [K.base(R * 0.6), hul(R * 1.1, R * 0.6, R * 0.6, 0, 26, 0, K.l, shape="tear"), box(1.2, R * 0.3, R * 0.3, 0, 26, R * 0.5, K.a), box(R * 0.6, 1.2, R * 0.24, 0, 25, R * 0.5, K.a), cyl(0.6, 20, y=3, c=K.d, seg=5), around(3, R * 0.8, lambda x, z, a: at(K.lamp(9), x, z), 60)]


@way("weather")
def instruments(K, R):
    return [box(R * 1.5, 2, R * 1.1, c=K.d), at(K.tank(R * 0.2), -R * 0.5, -R * 0.24, 2), at(K.dish(R * 0.28), R * 0.44, -R * 0.2, 11), cyl(1.6, 9, R * 0.44, 0, -R * 0.2, K.l, seg=6), at(K.mast(26), 0, R * 0.2, 2), at(K.cargo(R * 0.3), R * 0.5, R * 0.36, 2), at(K.lamp(9), -R * 0.6, R * 0.4, 2), at(K.wall(R * 1.1), 0, R * 0.82)]


@way("weather")
def spun_cups(K, R):
    return [at(K.house(R * 0.9, R * 0.8, 10), 0, 0), cyl(1.6, 22, c=K.d, seg=6), spinning(around(4, R * 0.62, lambda x, z, a: [beam(0, 22, 0, x, 22, z, 1.4, K.l), dom(R * 0.16, x, 22, z, K.a if int(a) % 180 else K.b, ry=R * 0.14)]), 70), at(K.cargo(7), R * 0.7, R * 0.7), at(K.cargo(7), -R * 0.7, -R * 0.7)]


@way("weather")
def sky_ring(K, R):
    return [tor(R * 0.72, 1.6, y=18, c=K.a, pitch=20), legs(K, 3, R * 0.9, R * 0.66, 16, 1.8, 0), at(K.tank(R * 0.32)), at(K.mast(24)), at(K.hut(R * 0.2, 7), R * 0.56, R * 0.7)]


@way("sails")
def sails_two(K, R):
    return [at(K.sheet(R * 1.0, R * 0.7), -R * 0.42, -R * 0.36, 12, rot=14), at(K.sheet(R * 1.0, R * 0.7), R * 0.4, R * 0.4, 9, rot=14), at(K.mast(24), 0, 0), at(K.cargo(7), R * 0.6, -R * 0.5)]


@way("sails")
def sails_wheel(K, R):
    return [around(4, R * 0.56, lambda x, z, a: at(K.sheet(R * 0.56, R * 0.72), x, z, 11, rot=a)), at(K.hut(R * 0.28, 14))]


@way("sails")
def sails_row(K, R):
    return [row(3, R * 0.64, lambda x, i: at(K.sheet(R * 0.5, R * 1.5), x, 0, 7 + i * 3)), at(K.arm(R * 1.9), 0, -R * 0.1, 5), at(K.arm(R * 1.9), 0, R * 0.5, 5)]


@way("sails")
def sails_fan(K, R):
    return [around(5, R * 0.6, lambda x, z, a: at(K.sheet(R * 0.42, R * 0.84), x, z + R * 0.3, 10 + abs(a) / 20, rot=a), -76, 152), at(K.mast(20), 0, R * 0.4), at(K.base(R * 0.26), 0, R * 0.4)]


@way("sails")
def sails_big(K, R):
    return [at(K.sheet(R * 1.6, R * 1.2), 0, -R * 0.12, 15), at(K.mast(26), R * 0.7, R * 0.6), at(K.mast(26), -R * 0.7, R * 0.6), at(K.arm(R * 1.5), 0, R * 0.6, 17), at(K.lamp(10), 0, R * 0.86)]


@way("panel")
def panel_one(K, R):
    return [at(K.sheet(R * 1.5, R * 1.1), 0, 0, 7), cyl(1.6, 6, c=K.d, seg=6), box(R * 0.8, 1.4, R * 0.5, c=K.d)]


@way("panel")
def panel_two(K, R):
    return [at(K.sheet(R * 0.8, R * 1.2), -R * 0.46, 0, 6), at(K.sheet(R * 0.8, R * 1.2), R * 0.46, 0, 6), at(K.arm(R * 1.7), 0, 0, 3)]


@way("panel")
def panel_turned(K, R):
    return [at(K.sheet(R * 1.1, R * 0.7), 0, -R * 0.4, 8, rot=20), at(K.sheet(R * 0.9, R * 0.6), R * 0.1, R * 0.44, 5, rot=-12), at(K.cargo(R * 0.4), -R * 0.66, R * 0.4)]


@way("tripod")
def tripod_mast(K, R):
    return [legs(K, 3, R * 0.94, 1, 26, 1.8, 0), around(3, R * 0.94, lambda x, z, a: cyl(R * 0.13, 1.4, x, 0, z, K.d, seg=8)), at(K.dish(R * 0.44), 0, 0, 30), at(K.cargo(8), 0, R * 0.3)]


@way("tripod")
def tripod_lamps(K, R):
    return [legs(K, 3, R * 0.9, 0.5, 30, 1.4, 60), around(3, R * 0.5, lambda x, z, a: box(R * 0.8, 1, 1, x * 0.6, 12, z * 0.6, K.a, rot=a), 0), sph(R * 0.17, y=30, c=K.g, e=0.8), around(3, R * 0.9, lambda x, z, a: at(K.cargo(R * 0.3), x, z, rot=a), 60)]


@way("tripod")
def tripod_arms(K, R):
    return [K.base(R * 0.4), cyl(1.8, 24, c=K.d, seg=6), around(3, R * 0.44, lambda x, z, a: at(K.arm(R * 0.9), x, z, 24, rot=a + 90)), around(3, R * 0.88, lambda x, z, a: [beam(x, 24, z, x * 0.7, 0, z * 0.7, 0.8, K.l), lit(1.2, x, 26, z, K.w if a else K.g)])]


@way("tripod")
def tripod_drum(K, R):
    return [legs(K, 3, R * 0.96, R * 0.3, 15, 2.2, 30), at(K.tank(R * 0.4), y=13), around(3, R * 0.84, lambda x, z, a: at(K.lamp(8), x, z), 90)]


@way("tripod")
def tripod_ring(K, R):
    return [tor(R * 0.66, 1.4, y=14, c=K.l), legs(K, 3, R * 0.94, R * 0.6, 15, 1.8, 0), legs(K, 3, R * 0.64, 0, 24, 1, 60, K.a), at(K.hut(R * 0.26, 8)), lit(1.6, y=25, c=K.g)]


@way("stalls")
def stalls_row(K, R):
    return [row(3, R * 0.6, lambda x, i: [at(K.sheet(R * 0.52, R * 0.6), x, -R * 0.4, 9 + i % 2 * 2), at(K.cargo(R * 0.3), x, -R * 0.4, rot=i * 20)]), row(2, R * 0.7, lambda x, i: [at(K.sheet(R * 0.6, R * 0.56), x, R * 0.44, 10), at(K.cargo(R * 0.3), x, R * 0.44)]), at(K.lamp(10), 0, R * 0.02)]


@way("stalls")
def stalls_round(K, R):
    return [around(6, R * 0.64, lambda x, z, a: at(K.sheet(R * 0.54, R * 0.4), x, z, 9 + int(a) % 7, rot=a)), at(K.tank(R * 0.2)), around(3, R * 0.34, lambda x, z, a: at(K.cargo(R * 0.24), x, z, rot=a), 30)]


@way("stalls")
def stalls_corner(K, R):
    return [at(K.sheet(R * 1.5, R * 0.5), 0, -R * 0.6, 10), at(K.sheet(R * 0.5, R * 1.1), -R * 0.56, R * 0.3, 9), at(K.hut(R * 0.3, 9), R * 0.44, R * 0.42), row(3, R * 0.4, lambda x, i: at(K.cargo(R * 0.28), x + R * 0.1, -R * 0.18, rot=i * 30)), at(K.lamp(11), R * 0.76, -R * 0.1)]


@way("train")
def train_three(K, R):
    return [both(box(1.4, 1.2, R * 2.1, R * 0.2, 0, 0, K.l)), row(7, R * 0.3, lambda z, i: box(R * 0.7, 0.8, 2, 0, 0, z, K.d)), at(K.house(R * 0.5, R * 0.6, 9), 0, -R * 0.68, 1.6), at(K.cargo(R * 0.6), 0, 0, 1.6), at(K.tank(R * 0.24), 0, R * 0.64, 2)]


@way("train")
def train_station(K, R):
    return [box(1.4, 1.2, R * 2, -R * 0.52, 0, 0, K.l), box(1.4, 1.2, R * 2, -R * 0.16, 0, 0, K.l), row(3, R * 0.62, lambda z, i: [box(R * 0.5, 7, R * 0.54, -R * 0.34, 1.6, z, [K.c, K.b, K.c][i], t=0.1), box(R * 0.3, 1, R * 0.4, -R * 0.34, 8.6, z, K.a if i == 1 else K.d)]), box(R * 0.6, 3, R * 1.6, R * 0.4, 0, 0, K.d), at(K.sheet(R * 0.6, R * 1.1), R * 0.4, 0, 12), at(K.lamp(10), R * 0.4, -R * 0.7, 3), at(K.cargo(7), R * 0.4, R * 0.7, 3)]


@way("train")
def train_turntable(K, R):
    return [cyl(R * 0.72, 1.4, c=K.d), tor(R * 0.72, 1, y=1.4, c=K.l), both(box(1.4, 1.2, R * 2, R * 0.18, 1, 0, K.a)), at(K.house(R * 0.46, R * 0.9, 9), 0, 0, 2.4), at(K.cargo(R * 0.44), 0, R * 0.8, 2), at(K.hut(R * 0.22, 8), R * 0.8, -R * 0.5)]


@way("house")
def house_plain(K, R):
    return [K.house(R * 1.4, R * 1.3, 13), at(K.hut(R * 0.24, 7), R * 0.8, R * 0.44), at(K.lamp(9), -R * 0.6, -R * 0.84)]


@way("house")
def house_pair(K, R):
    return [at(K.house(R * 0.8, R * 1.1, 13), -R * 0.4, R * 0.1), at(K.house(R * 0.7, R * 0.8, 10), R * 0.5, -R * 0.16, rot=90), at(K.cargo(7), R * 0.4, R * 0.7), at(K.lamp(9), R * 0.1, -R * 0.8)]


# ---------------------------------------------------------------------------------------------------- what grows
GREEN = ("stalks", "tendrils", "pustules", "rootknot", "spore", "fungus", "pebble", "shard")


@way("stalks")
def stalks_tuft(K, R):
    return [around(6, 1, lambda x, z, a: [beam(x * R * 0.2, 0, z * R * 0.2, x * R * (0.6 + int(a) % 7 * 0.05), 14, z * R * (0.6 + int(a) % 7 * 0.05), 1.6, K.b), at(grow(K, R * 0.2), x * R * (0.62 + int(a) % 7 * 0.05), z * R * (0.62 + int(a) % 7 * 0.05), 13, rot=a)]), sph(0, c=K.c, rx=R * 0.4, ry=6), lit(1.8, y=7, c=K.g)]


@way("stalks")
def stalks_lamps(K, R):
    return [around(5, R * 0.6, lambda x, z, a: at(K.lamp(12 + int(a) % 11), x, z, rot=a)), at(K.lamp(24), 0, 0), at(K.base(R * 0.4))]


@way("stalks")
def stalks_reeds(K, R):
    return [row(3, R * 0.6, lambda x, i: row(3, R * 0.56, lambda z, j: con(1.7, 14 + (i * 5 + j * 3) % 9, x, 8, z, K.c if (i + j) % 2 else K.l, pitch=80, r2=0.3, rot=(i * 40 + j * 70) % 360) if (i + j) % 2 else at(grow(K, R * 0.24), x, z, rot=i * 50 + j * 80)))]


@way("stalks")
def stalks_fans(K, R):
    return [around(4, R * 0.44, lambda x, z, a: at(K.sheet(R * 0.6, R * 0.7), x, z, 9 + int(a) // 45, rot=a), 30), beam(0, 0, 0, 0, 18, 0, 2, K.b), sph(R * 0.12, y=18, c=K.g, e=0.8, seg=8)]


@way("tendrils")
def tendrils_star(K, R):
    return [around(5, 1, lambda x, z, a: [beam(x * R * 0.1, 7, z * R * 0.1, x * R * 0.6, 4, z * R * 0.6, 3, K.c), at(grow(K, R * 0.24), x * R * 0.74, z * R * 0.74, 1, rot=a)]), sph(0, y=4, c=K.b, rx=R * 0.3, ry=6), at(grow(K, R * 0.24), y=9), lit(1.4, R * 0.2, 9, R * 0.2, K.g)]


@way("tendrils")
def tendrils_arch(K, R):
    return [row(3, R * 0.62, lambda z, i: tor(R * (0.5 + 0.16 * (i % 2)), 1.7, (i % 2) * 5 - 2.5, 0, z, K.c if i % 2 else K.b, pitch=90, rot=(i % 2) * 30 - 15)), row(2, R * 0.66, lambda z, i: at(grow(K, R * 0.34), R * (0.2 - i * 0.4), z, rot=i * 100)), lit(1.6, 0, 12, 0, K.g)]


@way("tendrils")
def tendrils_curl(K, R):
    return [tor(R * 0.6, 2.4, -R * 0.24, 2, 0, K.c, pitch=8), tor(R * 0.4, 2, R * 0.44, 3, R * 0.3, K.b, pitch=-10), at(grow(K, R * 0.36), -R * 0.24, 0, 1), at(grow(K, R * 0.24), R * 0.44, R * 0.3, 1, rot=90), at(grow(K, R * 0.28), R * 0.4, -R * 0.56, rot=200)]


@way("pustules")
def pustules_field(K, R):
    return [around(6, 1, lambda x, z, a: sph(0, x * R * (0.34 + int(a) % 4 * 0.1), 0, z * R * (0.34 + int(a) % 4 * 0.1), K.b if int(a) % 40 else K.c, rx=R * (0.16 + int(a) % 7 * 0.02), ry=5 + int(a) % 5)), at(grow(K, R * 0.36), y=2), around(3, R * 0.8, lambda x, z, a: at(grow(K, R * 0.18), x, z, rot=a), 30)]


@way("pustules")
def pustules_pods(K, R):
    return [at(K.hut(R * 0.4, 10), -R * 0.3, R * 0.2), at(K.hut(R * 0.3, 8), R * 0.44, R * 0.4), at(K.hut(R * 0.26, 7), R * 0.3, -R * 0.44), at(K.hut(R * 0.2, 6), -R * 0.44, -R * 0.6)]


@way("pustules")
def pustules_mat(K, R):
    return [K.base(R * 0.9), around(5, R * 0.52, lambda x, z, a: [dom(R * 0.2, x, 2, z, K.c, ry=5), sph(R * 0.08, x, 7, z, K.g, 0.8, seg=8)], 20), dom(R * 0.26, y=2, c=K.a, ry=7)]


@way("rootknot")
def knot_rings(K, R):
    return [tor(R * 0.52, R * 0.12, 0, 5, 0, K.c, pitch=34), tor(R * 0.5, R * 0.11, 0, 5, 0, K.b, pitch=-30, rot=60), at(grow(K, R * 0.34), y=4), around(4, R * 0.8, lambda x, z, a: at(grow(K, R * 0.22), x, z, rot=a), 20)]


@way("rootknot")
def knot_legs(K, R):
    return [around(7, 1, lambda x, z, a: beam(x * R * 0.9, 0, z * R * 0.9, x * R * 0.2, 12, z * R * 0.2, 2.6, K.b if int(a) % 2 else K.c)), at(K.tank(R * 0.36), y=6), around(3, R * 0.66, lambda x, z, a: sph(R * 0.08, x, 6, z, K.g, 0.8, seg=8), 70)]


@way("rootknot")
def knot_heap(K, R):
    return [at(K.wall(R * 1.6), 0, 0, 0, rot=20), at(K.wall(R * 1.6), 0, 0, 3, rot=80), at(K.wall(R * 1.6), 0, 0, 1, rot=140), sph(R * 0.22, y=8, c=K.a), lit(1.6, y=14, c=K.g)]


@way("spore", "fungus")
def small_caps(K, R):
    return [at(K.hut(R * 0.46, 6), -R * 0.3, R * 0.2), at(K.hut(R * 0.32, 5), R * 0.46, R * 0.3), at(K.hut(R * 0.26, 4), R * 0.14, -R * 0.56)]


@way("spore", "fungus")
def small_puffs(K, R):
    return [sph(0, c=K.d, rx=R * 0.86, ry=1.6), around(3, R * 0.56, lambda x, z, a: at(grow(K, R * (0.34 + int(a) % 7 * 0.02)), x, z, 1, rot=a), 70), at(grow(K, R * 0.26), R * 0.1, 0, 1.4)]


@way("spore", "fungus")
def small_lamps(K, R):
    return [around(4, R * 0.5, lambda x, z, a: at(K.lamp(6 + int(a) % 7), x, z, rot=a), 20), sph(0, c=K.c, rx=R * 0.44, ry=2.4)]


@way("pebble", "shard")
def small_spikes(K, R):
    return [around(4, R * 0.66, lambda x, z, a: at(grow(K, R * (0.26 + int(a) % 3 * 0.05)), x, z, rot=a * 1.3), 25), at(grow(K, R * 0.48), rot=40)]


@way("pebble", "shard")
def small_goods(K, R):
    return [at(K.cargo(R * 0.9), -R * 0.24, R * 0.16, rot=20), at(K.cargo(R * 0.6), R * 0.5, -R * 0.36, rot=70), at(K.cargo(R * 0.44), -R * 0.5, -R * 0.6)]


@way("pebble", "shard")
def small_shards(K, R):
    return [at(grow(K, R * 0.56), -R * 0.36, R * 0.1, rot=20), at(grow(K, R * 0.42), R * 0.46, R * 0.36, rot=130), at(grow(K, R * 0.32), R * 0.24, -R * 0.56, rot=250)]


@way("lamp")
def lamp_one(K, R):
    return [K.lamp(R * 1.3), around(4, R * 0.6, lambda x, z, a: cyl(1, 2, x, 0, z, K.a, seg=6), 45)]


@way("lamp")
def lamp_pair(K, R):
    return [at(K.lamp(R * 1.2), -R * 0.5, R * 0.1), at(K.lamp(R * 0.9), R * 0.5, -R * 0.1, rot=180), box(R * 1.2, 1, 1.6, c=K.d)]


@way("lamp")
def lamp_goods(K, R):
    return [at(K.lamp(R * 1.3), -R * 0.3, 0), at(K.cargo(R * 0.6), R * 0.44, R * 0.2, rot=20)]


@way("lamp")
def lamp_foot(K, R):
    return [at(K.base(R * 0.7)), at(K.lamp(R * 1.2), y=2.6)]
