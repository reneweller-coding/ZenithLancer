"""The parts share one core: src/ and the files named below are the same in the repositories lying side by side
(ZenithLancer, ZenithLancer2 ...); what makes a part itself is part/Part.h, data/ and assets/.

    python tools/sync_core.py            what differs between the parts (exit 1 when something does)
    python tools/sync_core.py --push     this repository's core copied to the others

--push stops when another part's copy holds changes of its own that are not committed yet: those come here first.
"""
import filecmp
import hashlib
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SIDE = os.path.dirname(HERE)
PARTS = sorted(d for d in os.listdir(SIDE) if d.startswith("ZenithLancer") and os.path.isfile(os.path.join(SIDE, d, "part", "Part.h")))
FILES = ("tools/sync_core.py",)


def core(root):
    """Every core file of a repository, as paths relative to it."""
    out = ["src/" + n for n in sorted(os.listdir(os.path.join(root, "src")))]
    return out + [f for f in FILES if os.path.exists(os.path.join(root, f))]


def digest(path):
    return hashlib.sha1(open(path, "rb").read()).hexdigest() if os.path.exists(path) else ""


def dirty(root):
    """The core files with changes that are not committed."""
    r = subprocess.run(["git", "-C", root, "status", "--porcelain", "--", "src", *FILES], capture_output=True, text=True, check=True)
    return {line[3:].strip().strip('"') for line in r.stdout.splitlines()}


def main():
    push = "--push" in sys.argv[1:]
    mine = core(HERE)
    bad = 0
    for part in PARTS:
        root = os.path.join(SIDE, part)
        if os.path.normcase(root) == os.path.normcase(HERE) or not os.path.isdir(root):
            continue
        theirs = set(core(root))
        differs = [f for f in mine if f not in theirs or not filecmp.cmp(os.path.join(HERE, f), os.path.join(root, f), shallow=False)]
        extra = sorted(theirs - set(mine))
        if push and (differs or extra):
            # A change made over there would be lost: only files that still are what this script last wrote there go.
            mark = os.path.join(root, "work", "core_from.txt")
            wrote = dict(l.split(" ", 1)[::-1] for l in open(mark, encoding="utf-8").read().splitlines()) if os.path.exists(mark) else {}
            foreign = [f for f in differs + extra if f in dirty(root) and wrote.get(f) != digest(os.path.join(root, f))]
            if foreign and "--force" not in sys.argv:
                print("%s: changed there and not committed: %s" % (part, " ".join(sorted(foreign))))
                bad += 1
                continue
            for f in differs:
                shutil.copyfile(os.path.join(HERE, f), os.path.join(root, f))
            for f in extra:
                os.remove(os.path.join(root, f))
            wrote.update({f: digest(os.path.join(HERE, f)) for f in mine})
            os.makedirs(os.path.dirname(mark), exist_ok=True)
            with open(mark, "w", encoding="utf-8", newline="\n") as m:
                m.write("".join("%s %s\n" % (h, f) for f, h in sorted(wrote.items())))
            print("%s: %d copied, %d removed" % (part, len(differs), len(extra)))
        elif differs or extra:
            print("%s: differs in %s" % (part, " ".join(differs + extra)))
            bad += 1
        else:
            print("%s: the same core" % part)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
