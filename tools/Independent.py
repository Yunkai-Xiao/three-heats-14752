"""Independent arithmetic check for the two engine CSVs. Python 3.10+, no packages."""
from pathlib import Path
from collections import Counter
from itertools import product
import csv
import sys

if not __debug__:
    raise RuntimeError("Run without -O so that validation is enabled.")
base = Path(__file__).resolve().parents[1]
data = Path(sys.argv[1]) if len(sys.argv) > 1 else base / 'reference' / 'Saved'


def compute(deck):
    t, n, steel, damage, misses, empty, waste = 1, 0, 0, 0, 0, 0, 0
    events = []
    for night in range(1,4):
        for pos, card in enumerate(deck,1):
            before = t, n
            if card == 'H':
                if n == 0:
                    empty += 1
                elif t in (3,4,5):
                    n -= 1
                    t -= 1
                    steel += 1
                else:
                    misses += 1
            else:
                if card == 'M':
                    kept = min(3-n, 2)
                    n += kept
                    waste += 2-kept
                t = max(0, t + {'C':3, 'M':1, 'W':-3}[card])
                if t > 6:
                    t = 1
                    damage += 1
            cool = max(0,t-1) if pos==6 else -1
            events.append((deck, night, pos, card, *before, t, n, steel, damage, misses, empty, waste, cool))
        t = max(0,t-1)
        if damage >= 2:
            break
    outcome = "shutdown" if damage >= 2 else "delivered" if steel >= 5 else "short"
    return (deck, steel, damage, misses, len(events), t, n, empty, waste, outcome), events


def table(file):
    with (data / file).open(encoding="utf-8-sig",newline="") as f:
        rows=csv.reader(f)
        header=next(rows)
        return header,[tuple(item if i in (0,3 if file=="Trace.csv" else 9) else int(item)
                             for i,item in enumerate(row)) for row in rows]


names, trace = table("Trace.csv")
assert names == "line night position card heat_before ore_before heat ore plates burns bad_temp dry overflow cooled".split()
expected = [e for s in ("CMHHWM","CMHWHM","CCMHHW") for e in compute(s)[1]]
assert trace == expected, next((str((i,a,b)) for i,(a,b) in enumerate(zip(trace,expected)) if a != b),"trace length")
names, rows = table("Census.csv")
assert names == "deck plates burns bad_temp draws heat ore dry overflow outcome".split()
results = {r[0]:r for r in rows}
assert len(rows) == len(results) == 4096
for seq in product("CMWH",repeat=6):
    deck = "".join(seq)
    assert compute(deck)[0] == results[deck], (deck,compute(deck)[0],results.get(deck))
totals = Counter(row[-1] for row in rows)
assert totals == {"delivered":114,"short":2505,"shutdown":1477}
print(f"PASS trace={len(trace)} lines={len(results)} peak={max(row[1] for row in rows)}")
print(f"PASS shipped={totals['delivered']} short={totals['short']} shutdown={totals['shutdown']}")
