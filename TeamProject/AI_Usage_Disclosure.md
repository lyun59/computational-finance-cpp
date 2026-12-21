# AI Usage Disclosure

**FRE-GY 6883 · Team 3 · Q2 2026 Russell 3000 Earnings Event Study**

## Tool(s)

OpenAI Codex

## Purpose

We used Codex to brainstorm ways to organize the event study, identify edge cases and debug our C++ code.

## Influenced components

Codex helped revise `EventStudy.cpp` and `MarketData.cpp` so that users can view available prices for sector outliers while keeping those stocks out of the bootstrap samples. It also helped draft the README and weekly progress report and create the UML diagram and presentation from the project code and results.

## Validation reported for the course submission

Codex checked the outlier lookup and compared the results with a separate Python calculation. All 1,080 AAR and CAAR table rows matched at the displayed precision for N = 30 and N = 60. Codex also ran `make validate-model`. The course-provided ONNX model agreed with 82 of 90 known release times.
