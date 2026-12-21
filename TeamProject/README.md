# Russell 3000 earnings event study

**Q2 2026 · Team 3 · C++17, libcurl, ONNX Runtime and gnuplot**

We grouped stocks by earnings surprise within each sector and compared their daily log returns with IWV. By the end of the 60-return window, the highest-ranked group had a mean cumulative abnormal log return of −0.44%, compared with −8.98% for the lowest-ranked group. The difference includes the days before the release.

![Cumulative average abnormal log returns by sector-relative earnings surprise](caar.svg)

## My contribution · Doris Lee

- [MarketData.cpp](MarketData.cpp) retrieves adjusted closes through libcurl, checks dates, duplicates and prices, and retries transient failures with bounded timeouts.
- [DataUtils.cpp](DataUtils.cpp) handles UTC dates and derives the start of the requested history. The IWV series determines which sessions are expected for every stock.
- The client writes a temporary file before renaming it into the cache. A separate snapshot marker allows interrupted downloads to resume without mixing them into the original price file.

[Full team credits](MEMBER_TASKS.md) · [AI disclosure](AI_Usage_Disclosure.md)

## Try the missing-price case

From the repository root, run `make demo` on Linux with GNU Make, g++, Python 3 and libcurl development headers. The demo uses the original analysis code with observed release times. It runs in a temporary directory without a token, ONNX Runtime or a display.

[The synthetic generator](demo.py) creates 108 fictional tickers in two sectors and omits one adjusted close for DEMO010. Four sector outliers are trimmed. The study should identify the missing date as 2026-07-08 and use 103 of the remaining 104 stocks. The demo checks this failure case. The chart above uses the separate course dataset.

## Sample and method

The portfolio results use the original price file through **7 December 2026** with no supplemental cache. Replacing it with a later snapshot changes which histories are complete.

| Sector rank | Assigned | Usable at ±30 | Usable at ±60 | Mean CAAR at +30 |
| --- | ---: | ---: | ---: | ---: |
| Beat | 804 | 804 | 793 | −0.44% |
| Meet | 806 | 806 | 803 | −2.35% |
| Miss | 804 | 801 | 792 | −8.98% |
| **Total** | **2,414** | **2,411** | **2,388** | |

1. [Rank](Earnings.cpp) the 2,504 announcements by percentage surprise inside each sector. Remove the bottom and top 2% rounded down per tail, excluding 90 observations. Split the rest into thirds. The names refer to relative ranks, so a Beat can have a negative surprise.
2. [Align](Stock.cpp) after-close releases to the next session. Use known release times first. For unknown times, accept a course model prediction at confidence ≥65%, otherwise use the announcement session or the next trading date.
3. Require 2N + 1 adjusted closes for 2N returns. Subtract the IWV log return on each corresponding day. At N = 30, the first price is on day −30 and the first return is on day −29.
4. [Bootstrap](Bootstrap.cpp) each group 1,000 times with 30 stocks per draw, sampled with replacement. Average the daily abnormal returns within each draw and accumulate them to obtain CAAR. The plot shows the mean path across draws.

The timing model agreed with 82 of 90 observed labels. At the confidence threshold it accepted 87 and matched 81. Training overlap is unknown. These figures describe agreement on this sample. The group differences are descriptive and can reflect sector composition, missing observations or timing uncertainty.

## Full study with local inputs

The raw market data, course model and live cache are excluded from the public repository. To use the original workflow, supply the following files beside the executable. The [demo generator](demo.py) illustrates the three CSV schemas.

| File | Columns or purpose |
| --- | --- |
| `Russell3000EarningsAnnouncements_Q2_2026.csv` | `ticker,date,period_ending,estimate,reported,surprise,surprise%,report_time` |
| `sectors.csv` | `ticker,sector` |
| `prices.csv` | `Ticker,Date,Adjusted_close` including IWV |
| `announcement_timing_model.onnx` | Course model for unknown release times and model validation |

On Linux, use the ONNX Runtime C++ distribution with its include and lib directories. The full build requires the runtime even when the model file is absent. The chart menu additionally requires gnuplot with X11.

```bash
cd TeamProject
export ONNXRUNTIME_ROOT=/path/to/onnxruntime
make
printf '1\n30\n6\n' | ./eventstudy --offline
make validate-model
```

Offline mode uses the active snapshot in `cache/latest.txt` when present. Start with a fresh directory to use only the supplied CSVs. For live requests, set `EOD_API_TOKEN` or point `EOD_API_TOKEN_FILE` to a private file outside the checkout. Running `./eventstudy --live` requests a new snapshot and can consume API quota.
