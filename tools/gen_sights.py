"""Writes the capital ships that cruise below the field and the landmarks of the missions, for every part:

    python tools/gen_sights.py [PART DATADIR]        (without arguments: part 1 into this repository's data/)

data/models/capital.txt (their models), data/capitals.txt (whose they are, what they do), data/models/landmarks.txt and
data/enemies/landmarks.txt. Which of them a ground sees stands in the themes ("fleet", "landmark"), by hand. The designs
are in tools/sights/part1.py, part2.py ..., each part's for its own peoples; the kit they are built with in kit.py."""
import importlib
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
part = sys.argv[1] if len(sys.argv) > 1 else "1"
data = sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(HERE), "data")
s = importlib.import_module("sights.part" + part).build()


def write(rel, head, body):
    with open(os.path.join(data, rel), "w", encoding="utf-8", newline="\n") as f: f.write(head + body)


NOTE = "Written by tools/gen_sights.py (part one's repository).\n"
write("models/capital.txt", "# The capital ships between the ground and the field (docs/DATA.md, \"Capital ships\"). " + NOTE, "".join(str(m) for m in s.ships))
write("capitals.txt", "# Whose the capital ships are and what they do (docs/DATA.md, \"Capital ships\"). " + NOTE, "\n" + "\n".join(s.capitals))
write("models/landmarks.txt", "# The landmarks, one great sight a mission (docs/DATA.md, \"Landmarks\"). " + NOTE, "".join(str(m) for m in s.sights))
write("enemies/landmarks.txt", "# The landmarks' entries (docs/DATA.md, \"Landmarks\"). " + NOTE, "\n" + "\n".join(s.entries))
print("part", part, len(s.ships), "ships,", len(s.sights), "landmark models,", len(s.entries), "landmarks")
