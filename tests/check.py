"""Run all twelve examples and check their printed results."""
import math
import re
import subprocess
from pathlib import Path

root = Path(__file__).resolve().parents[1]
examples = {
    1: [21.68],
    2: [21.68, 11.43, 0.58, 0.38],
    3: [round(29 / 12, 5)] * 2,
    4: [21.68, 11.43, 4.72, 4.86],
    5: [0.26, 28.39, 1.04],
    6: [21.681, 21.681, 11.426, 11.426],
    7: [21.682],
    8: [0.0168, 0.0168],
    9: [2.13293, 2.37561, 3.03039],
}


def check(n, output):
    lines = output.strip().splitlines()
    if n == 3:
        values = list(map(float, lines))
    else:
        if n in (6, 7):
            lines = [line for line in lines if "price" in line.lower()]
        values = [float(line.split()[-1]) for line in lines
                  if re.search(r"[:=]\s+\S+$", line)]
    if n in examples:
        return values == examples[n]
    if not all(map(math.isfinite, values)):
        return False
    # Time-seeded simulations get broad sanity checks, independent of a particular draw.
    if n == 10:
        price, error, delta, gamma = values
        return 1 < price < 2 and 0 < error < 0.05 and 0 < delta < 1 and gamma >= 0
    if n == 11:
        cv, cv_error, cv_delta, direct, error, delta = values
        return (1 < cv < 2 and abs(cv - direct) < 0.15 and 0 < cv_error < error
                and 0 < cv_delta < 1 and 0 < delta < 1)
    return len(values) == 4 and 1 < values[0] < 4 and all(0 < d < 1 for d in values[1:])


for number in range(1, 13):
    name = f"HW{number:02}"
    result = subprocess.run([root / "build" / name], timeout=15, check=True, text=True,
                            input="106 1.15125 0.86862 1.00545 8 100\n" if number == 2 else "",
                            stdout=subprocess.PIPE)
    if not check(number, result.stdout):
        raise SystemExit(f"{name} unexpected output\n{result.stdout}")
    print(f"{name} passed")
