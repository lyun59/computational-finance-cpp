# Computational Finance in C++

**Doris Lee** · FRE-GY 6883 · Fall 2026

How do stocks respond to earnings surprises, and how much does missing market data change the sample? Our five-person [Russell 3000 event study](TeamProject/) examines 2,504 announcements. My work focused on getting reliable price histories into the analysis. The [12 individual exercises](#individual-exercises) cover option pricing, hedging and numerical methods.

## Russell 3000 earnings event study

I implemented the [market data client](TeamProject/MarketData.cpp) and [date utilities](TeamProject/DataUtils.cpp). The client validates adjusted closes, retries transient HTTP failures and saves price snapshots using atomic file replacement. The trading calendar comes from IWV, the benchmark ETF. A missing close can make a stock ineligible for a window even when its earnings data is complete.

![Mean cumulative abnormal log returns through day 30 for the Beat, Meet and Miss groups](TeamProject/caar.svg)

Of 2,414 stocks retained after sector trimming, **2,411 had all 61 prices** needed for the 30-session window on each side of the event. Extending the window to 60 sessions per side reduced coverage to 2,388. [Study design, data snapshot and limitations](TeamProject/README.md)

## Run locally

Use Linux, a C++17 compiler, GNU Make and Python 3. The team demo also needs libcurl development headers. Both commands run offline.

```bash
git clone https://github.com/lyun59/computational-finance-cpp.git
cd computational-finance-cpp
make demo       # Run the event study on synthetic prices with one missing close
make -j2 check  # Build and test all 12 individual programs
```

## Asian option pricing with a control variate

[HW11](Homework/HW11/PathDepOption04.cpp) simulates the payoff difference between arithmetic and geometric Asian calls, then adds back the analytical geometric call price. In one run with 30,000 paths per method, the estimated standard error fell by a factor of about **88**.

| Estimator | Call price | Estimated standard error | Delta |
| --- | ---: | ---: | ---: |
| Direct Monte Carlo | 1.43616 | 0.0121469 | 0.524832 |
| Geometric control variate | 1.42606 | 0.000138261 | 0.519952 |

Run `make build/HW11 && ./build/HW11` to repeat the comparison. The simulation uses a time-based seed, so estimates vary. The standard error measures sampling uncertainty.

## Individual exercises

| Code | Problem | Implementation |
| --- | --- | --- |
| [HW01](Homework/HW01/) | European call | Cox–Ross–Rubinstein terminal probabilities |
| [HW02](Homework/HW02/) | Vanilla and digital options | Interchangeable payoff functions |
| [HW03](Homework/HW03/) | Numerical integration | Trapezoidal and Simpson rules on a cubic with a known integral |
| [HW04](Homework/HW04/) | Bull and bear spreads | Backward induction and polymorphic payoffs |
| [HW05](Homework/HW05/) | Double digital, strangle and butterfly | Piecewise payoffs and [strike boundary tests](tests/payoffs.cpp) |
| [HW06](Homework/HW06/) | Replicating portfolios | Stock and cash positions at each lattice node |
| [HW07](Homework/HW07/) | American call | Early exercise decisions by the Snell envelope |
| [HW08](Homework/HW08/) | Coupon bond yield | Bisection and Newton–Raphson on a fixed bond example |
| [HW09](Homework/HW09/) | European options | Black–Scholes pricing with a discrete dividend adjustment |
| [HW10](Homework/HW10/) | Arithmetic Asian call | Monte Carlo price, delta and gamma |
| [HW11](Homework/HW11/) | Variance reduction | Geometric Asian call as a control variate |
| [HW12](Homework/HW12/) | Three-asset basket | Correlated paths and finite-difference deltas by asset |

Each folder builds independently with `make build/HW01` from the repository root, replacing the number as needed. For the interactive HW02 example, use `echo "106 1.15125 0.86862 1.00545 8 100" | ./build/HW02`.

[Tests](tests/) check the printed examples for HW01–09, payoff identities and boundaries for HW04–05, and broad numerical ranges for the stochastic examples. HW08 assumes a suitable bracket and initial guess. Its stopping rules do not guarantee a small price residual for arbitrary functions.

## Acknowledgments

I completed these exercises and the team project as part of **FRE-GY 6883 — Financial Computing**, taught by **Professor Song Tang** at the NYU Tandon School of Engineering in Fall 2026.

The exercises build on course examples. HW09 adapts Daniel Duffy's *Introduction to C++ for Financial Engineers* example and retains its original Datasim copyright notices. See [team contributions](TeamProject/MEMBER_TASKS.md) and [AI use in the team project](TeamProject/AI_Usage_Disclosure.md). OpenAI Codex assisted with portfolio documentation, the unified build, tests, synthetic demo and chart.
