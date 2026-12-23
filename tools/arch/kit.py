"""A world's way of building: a Kit names its colours and builds the same thirteen things as every other, each its own way.
schemes.py puts buildings together from them, special.py adds what only one world has."""
from parts import *


class Kit:
    """c walls and roofs, d dark parts, l light parts, a accent, b a second stuff (wood, cloth, clay), g the windows' and
    seams' light, w the warning lamps; skin: what the whole is made of (built, grown, crystal, rock)."""
    key, skin = "", None
    c, d, l, a, b, g, w = "#5a6474", "#3a424e", "#8a94a4", "#d8c040", "#7a6a5a", "#60c0ff", "#ff5040"

    # What a world must build (all about the origin, standing on y = 0, their front towards -z):
    # house( w, d, h )  a building over w by d          hut( r, h )   a small one of radius r
    # base( r )         a footing, its top at y = 3     mast( h )     a mast with its foot
    # tank( r )         a vessel                        dish( r )     an ear for the sky, about its middle
    # arm( l )          a beam along x about its middle rim( r )      what stands round a place
    # gun()             barrels to -z on a turning head cargo( s )    a piece of goods about s across
    # sheet( w, d )     a flat thing: panel, sail, leaf lamp( h )     a lamp on its post
    # wall( l )         a barrier along x

    def head(K, parts, y=0):
        """Parts of a turning head: the first carries the pivot."""
        parts = at(parts, y=y, group="head")
        parts[0][1]["pivot"] = "0,0"
        return parts

    def top(K, y, r=1.2, **kw):
        return lit(r, y=y, c=K.w, **kw)


WORLDS = {}


def world(cls):
    cls.key = cls.__name__.lower()
    WORLDS[cls.key] = cls()
    return cls


def mixed(key, colours, skin=None, **takes):
    """A new world from others' things: mixed( "xx", dict( c=..., d=... ), house="ju", mast="hn", ... ) takes each thing
    from the world named; what is not named comes from the first one."""
    first = WORLDS[next(iter(takes.values()))]
    space = {}
    for what in "house hut base mast tank dish arm rim gun cargo sheet lamp wall".split():
        src = type(WORLDS[takes[what]]) if what in takes else type(first)
        space[what] = getattr(src, what)
    cls = type(key.capitalize(), (Kit,), space)
    for k, v in colours.items(): setattr(cls, k, v)
    cls.skin = skin
    cls.key = key
    WORLDS[key] = cls()
    return cls
