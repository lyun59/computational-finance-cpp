"""Run the event study on an isolated synthetic panel. No credentials or downloads."""
import csv
import datetime as dt
import math
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile


def write_inputs(directory):
    start = dt.date(2026, 4, 1)
    dates = [start + dt.timedelta(days=i) for i in range(190)]
    sessions = [d for d in dates if d.weekday() < 5][:131]
    with (directory / "Russell3000EarningsAnnouncements_Q2_2026.csv").open("w") as events, \
         (directory / "sectors.csv").open("w") as sectors, \
         (directory / "prices.csv").open("w") as prices:
        event, sector, price = map(csv.writer, (events, sectors, prices))
        event.writerow(["ticker", "date", "period_ending", "estimate", "reported",
                        "surprise", "surprise%", "report_time"])
        sector.writerow(["ticker", "sector"])
        price.writerow(["Ticker", "Date", "Adjusted_close"])
        for day, date in enumerate(sessions):
            price.writerow(["IWV", date, 100 * math.exp(0.0003 * day)])
        for i in range(108):
            ticker = f"DEMO{i:03}"
            surprise = i % 54 - 26
            after = i % 2
            event.writerow([ticker, sessions[65], "2026-06-30", 1, 1 + surprise / 100,
                            surprise / 100, surprise, "AfterMarket" if after else "BeforeMarket"])
            sector.writerow([ticker, "Alpha" if i < 54 else "Beta"])
            for day, date in enumerate(sessions):
                if i == 10 and day == 70:
                    continue  # One missing close deliberately disqualifies a retained stock.
                jump = surprise / 1000 if day >= 65 + after else 0
                value = 50 * math.exp(0.0003 * day + 0.006 * math.sin(i + day / 5) + jump)
                price.writerow([ticker, date, round(value, 6)])


with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    write_inputs(root)
    binary = shutil.copy(sys.argv[1], root / "eventstudy")
    run = subprocess.run([binary, "--offline"], input="1\n30\n2\nDEMO010\n6\n",
                         text=True, stdout=subprocess.PIPE, check=True, timeout=20)
    print(run.stdout)
    if ("Retained stocks missing a complete price window: 1" not in run.stdout
            or "Missing adjusted close on" not in run.stdout
            or "Mean CAAR at +30" not in run.stdout):
        raise SystemExit("Unexpected synthetic window coverage")
    print("Passed. The incomplete history was excluded from the bootstrap.")
