"""What grows or lies about in a world: one small thing of its own for each, of one to four parts, about r across its half,
standing on y = 0. The functions that are no buildings (stones, spores, tendrils, shells, schemes.py) are made of it, so that
a pebble of the coral reef is a fan and one of the grave moon a headstone."""
from parts import *

GROWTH = {}


def grows(fn):
    GROWTH[fn.__name__.strip("_")] = fn
    return fn


def grow(K, r):
    return GROWTH.get(K.key, stone)(K, r)


def stone(K, r):
    return [sph(0, y=r * 0.2, c=K.c, rx=r * 0.8, ry=r * 0.5, rz=r * 0.6, seg=7), box(r * 0.6, r * 0.5, r * 0.5, r * 0.5, 0, r * 0.4, K.d, rot=30, t=0.3)]


# ---------------------------------------------------------------------------------------------------------- part one
@grows
def hv(K, r): return [hul(r * 1.8, r * 0.9, r * 0.8, y=r * 0.3, c=K.c, shape="cigar", seg=6), sph(r * 0.24, y=r * 0.7, z=-r * 0.3, c=K.g, e=0.5, seg=7)]
@grows
def la(K, r): return [box(r, r * 0.9, r, c=K.c, rot=45), box(r * 0.5, r * 0.4, r * 0.5, y=r * 0.9, c=K.g, e=0.4), beam(-r, 0.6, 0, r, 0.6, 0, 1, K.l)]
@grows
def co(K, r): return [con(r * 0.6, r * 1.3, y=r * 0.6, c=K.c, pitch=90, seg=8), sph(r * 0.3, y=r * 1.2, c=K.g, e=0.5, seg=7), around(3, r * 0.7, lambda x, z, a: box(r * 0.3, 1.4, r * 0.6, x, 0, z, K.a, rot=a))]
@grows
def vd(K, r): return [horn(r * 0.36, r * 1.3, -r * 0.2, r * 0.3, 0, K.c, rot=30, pitch=20), horn(r * 0.26, r, r * 0.3, r * 0.3, r * 0.2, K.l, rot=100, pitch=20), lit(r * 0.14, y=r * 0.6, c=K.g)]
@grows
def lv(K, r): return [cyl(r * 0.44, r * 1.1, -r * 0.3, 0, 0, K.c, seg=6), cyl(r * 0.4, r * 0.8, r * 0.4, 0, r * 0.24, K.d, seg=6), cyl(r * 0.36, r * 0.5, r * 0.2, 0, -r * 0.5, K.b, seg=6)]
@grows
def rv(K, r): return [row(3, r * 0.4, lambda x, i: con(r * 0.2, r * 1.5, x, r * 0.5, 0, K.l if i % 2 else K.c, pitch=60, rot=i * 40 - 40, seg=6)), tor(r * 0.36, r * 0.1, y=r * 0.4, c=K.a, seg=6)]
@grows
def cv(K, r): return [cyl(r * 0.8, r * 0.24, c=K.d, seg=9), con(r * 0.46, r * 1.4, y=r * 0.9, c=K.c, pitch=90, seg=8), sph(r * 0.2, r * 0.6, r * 0.3, r * 0.2, K.g, 0.4, seg=7)]
@grows
def kd(K, r): return [box(r * 0.8, r * 1.4, r * 0.36, c=K.c, rot=12), box(r * 1.2, r * 0.2, r * 0.8, c=K.d, rot=12), lit(r * 0.13, y=r * 1.4, c=K.g)]
@grows
def gd(K, r): return [tor(r * 0.7, r * 0.16, y=r * 0.16, c=K.b, seg=8), cry(r * 0.36, r * 1.3, y=r * 0.7, c=K.l, seg=5, pitch=84), cyl(r * 0.6, r * 0.12, c=K.d, seg=8)]
@grows
def rf(K, r): return [plt([(0, r * 0.6), (-r * 0.9, -r * 0.3), (-r * 0.4, -r * 0.9), (0, -r * 0.6), (r * 0.5, -r), (r * 0.9, -r * 0.2)], r * 0.16, y=r * 0.5, c=K.c, pitch=-16), sph(r * 0.24, 0, r * 0.2, r * 0.6, K.b, seg=7)]
@grows
def nm(K, r): return [cyl(r * 0.7, r * 0.6, c=K.b, seg=6), cyl(r * 0.5, r * 0.16, y=r * 0.6, c=K.a, seg=6), sph(r * 0.24, r * 0.7, r * 0.1, r * 0.5, K.g, 0.4, seg=7)]
@grows
def bs(K, r): return [box(r * 1.1, r * 0.3, r * 0.5, c=K.d), tor(r * 0.56, r * 0.22, y=r * 0.8, c=K.c, pitch=70, seg=8), lit(r * 0.14, y=r * 0.8, c=K.g)]
@grows
def cr(K, r): return [cry(r * 0.24, r * 1.7, y=r * 0.4, c=K.c, seg=4, pitch=12), cry(r * 0.2, r * 1.3, y=r * 0.4, c=K.l, seg=4, pitch=12, rot=90), tor(r * 0.5, r * 0.09, y=r * 0.4, c=K.a, seg=8)]
@grows
def my(K, r): return [cyl(r * 0.26, r * 0.8, c=K.l, seg=7), dom(r * 0.8, y=r * 0.7, c=K.a, ry=r * 0.5, seg=9), sph(r * 0.16, r * 0.3, r * 1.1, 0, K.l, seg=6)]
@grows
def wv(K, r): return [leaf(r, r * 0.8, r * 0.2, 0, r * 0.5, 0, K.c, drop=r * 0.3, m=1), sph(r * 0.26, y=r * 0.5, z=r * 0.2, c=K.b, seg=7)]
@grows
def ch(K, r): return [con(r * 0.3, r * 1.2, y=r * 0.6, c=K.c, r2=r * 0.7, pitch=70, seg=9), tor(r * 0.66, r * 0.1, y=r * 1.1, z=-r * 0.2, c=K.l, pitch=-20, seg=9), cyl(r * 0.5, r * 0.2, c=K.d, seg=7)]


# ---------------------------------------------------------------------------------------------------------- part two
@grows
def bg(K, r): return [cry(r * 0.3, r * 1.8, y=r * 0.4, c=K.c, seg=4, pitch=24, rot=35), cry(r * 0.24, r * 1.4, y=r * 0.3, c=K.d, seg=4, pitch=20, rot=-50), box(r * 0.8, 0.8, r * 0.2, y=0.2, c=K.g, e=0.3, rot=80)]
@grows
def ar(K, r): return [cyl(r * 0.4, r * 0.3, c=K.d, seg=8), sph(0, y=r * 0.7, c=K.c, rx=r * 0.6, ry=r * 0.5, seg=9), cyl(r * 0.24, r * 0.4, y=r * 1.1, c=K.l, seg=8, r2=r * 0.36)]
@grows
def ga(K, r): return [plt(star(4, r * 0.4, r), r * 0.14, y=r * 0.4, c=K.c), plt(star(4, r * 0.3, r * 0.8, 45), r * 0.14, y=r * 0.5, c=K.l), sph(r * 0.22, y=r * 0.6, c=K.a, seg=7)]
@grows
def nc(K, r): return [cry(r * 0.44, r * 1.5, y=r * 0.7, c=K.c, seg=6, pitch=8), tor(r * 0.5, r * 0.1, y=r * 0.7, c=K.a, pitch=90, seg=6), box(r * 0.3, r * 0.4, r * 0.3, c=K.d)]
@grows
def cm(K, r): return [cyl(r * 0.8, r * 0.18, y=r * 0.3, c=K.l, seg=5, pitch=20), cyl(r * 0.6, r * 0.18, -r * 0.2, r * 0.6, 0, K.c, seg=5, roll=18), cry(r * 0.2, r, r * 0.4, r * 0.5, 0, K.g, 0.2, seg=5, pitch=60)]
@grows
def kv(K, r): return [cyl(r * 0.8, r * 0.36, c=K.c, seg=9), cyl(r * 0.56, r * 0.12, y=r * 0.36, c=K.a, seg=9), box(r * 0.2, r * 0.12, r * 0.7, y=r * 0.48, c=K.d)]
@grows
def ns(K, r): return [tor(r * 0.6, r * 0.24, y=r * 0.24, c=K.c, seg=8), sph(0, -r * 0.2, r * 0.3, 0, K.l, rx=r * 0.22, ry=r * 0.3, seg=7), sph(0, r * 0.2, r * 0.3, r * 0.1, K.a, rx=r * 0.2, ry=r * 0.28, seg=7)]
@grows
def wr(K, r): return [box(r * 1.5, r * 0.3, r * 0.3, 0, 0, -r * 0.5, K.c), box(r * 0.3, r * 0.3, r * 1.2, -r * 0.5, 0, r * 0.1, K.c), box(r * 0.9, r * 0.36, r * 0.24, r * 0.1, 0, r * 0.3, K.g, 0.3, rot=-20)]
@grows
def tr(K, r): return [box(r * 0.9, r * 0.5, r * 0.9, c=K.c, t=-0.2), sph(r * 0.56, y=r * 0.8, c=K.b, seg=8)]
@grows
def bq(K, r): return [dom(r * 0.64, c=K.b, ry=r * 0.9, seg=9), tor(r * 0.6, r * 0.12, y=r * 0.2, c=K.c, seg=9), tor(r * 0.44, r * 0.1, y=r * 0.56, c=K.c, seg=8)]
@grows
def me(K, r): return [sph(r * 0.5, y=r * 0.5, c=K.c, seg=9), tor(r * 0.8, r * 0.1, y=r * 0.5, c=K.a, roll=24, seg=9)]
@grows
def fz(K, r): return [box(r * 0.9, r * 0.7, r * 0.7, -r * 0.2, 0, 0, K.c, rot=15), box(r * 0.6, r * 0.5, r * 0.6, r * 0.5, 0, r * 0.4, K.l, rot=50, pitch=10), cry(r * 0.18, r, 0, r * 0.7, -r * 0.4, K.g, 0.2, seg=5, pitch=50)]
