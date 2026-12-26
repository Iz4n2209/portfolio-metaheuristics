# Portfolio optimization with metaheuristics

Eight optimization algorithms, written in C++ from scratch, compete to build the best stock portfolio out of the IBEX 35, S&P 100 and S&P 500 universes. Each portfolio is fitted on ten years of data (2015–2024) and then tested on the year that follows (2025).

This repository contains the code and data for a metaheuristics coursework.

---

## The problem

Given `N` stocks, find a vector of weights `w` that

- sums to 1,
- keeps every **non-zero** weight inside `[lo, hi]` (a stock is either left out or held within those limits), and
- maximizes

```
fitness(w) = Σ wᵢ · profitᵢ  −  λ · sqrt(wᵀ Σ w)
```

where `profitᵢ` is the sum of the daily log-returns of stock `i` over the training period, `Σ` is the covariance matrix of the daily returns, and `λ = 500` sets how much risk is penalized.

The weight limits differ per dataset, so that the portfolios stay diversified as the universe grows:

| Dataset | Stocks | Training days | Test days | Weight range `[lo, hi]` |
|---|---|---|---|---|
| IBEX 35 | 30 | 2,559 | 254 | 0.005 – 0.08 |
| S&P 100 | 97 | 2,516 | 249 | 0.005 – 0.05 |
| S&P 500 | 457 | 2,516 | 249 | 0.005 – 0.02 |

The stock counts are the number of columns actually present in each CSV file.

## The contestants

| Name in the output | Idea | Evaluation budget |
|---|---|---|
| `Greedy` | Rank stocks by profit minus an average-covariance penalty and fill the portfolio from the top, up to `hi` each | 1 |
| `RandomSearch` | Sample random valid portfolios, keep the best | 10,000 |
| `LocalSearch` | First-improvement search; a move transfers a share of one stock's weight to another | 100,000 (500,000 for S&P 500) |
| `AM-Best` | Memetic algorithm: generational GA with BLX-α crossover, plus local search on the best 10 % of the population every 10 generations | 10,000 |
| `BMB` | Multi-start: independent local searches from random starts, budget split evenly | 10,000 |
| `ILS-BL` | Iterated local search: perturb 20 % of the positions, then local search | 10,000 |
| `ES` | Simulated annealing with a modified Cauchy cooling schedule | 10,000 |
| `ILS-ES` | Iterated local search, with simulated annealing as the inner search | 10,000 |

A steady-state GA (`AGE`) is also implemented in `src/`, but it is not part of the comparison run by `main.cpp`.

Every algorithm is run **50 times** with consecutive seeds (`seed + run`), so the numbers you get are reproducible.

## Build and run

You need a C++ compiler and **CMake 4.0 or newer**. The commands below are run from the repository root, because the parameter files use paths relative to it.

```bash
cmake -S src -B src/build
cmake --build src/build
```

The executable is written to the repository root (`main`, or `main.exe` on Windows). Then pick a dataset:

```bash
./main exe_params/params_ibex_35.txt
./main exe_params/params_syp_100.txt
./main exe_params/params_syp_500.txt
```

The S&P 500 run has the largest problem size and the biggest local-search budget, so it is the one that takes the longest.

## What you get

A table on the console, one row per algorithm, averaged over the 50 runs:

| Column | Meaning |
|---|---|
| Fitness 15-24 | Fitness on the training period (this is what the algorithms optimize) |
| Fitness 25 | The same portfolio's fitness on the 2025 test data |
| Beneficio 25 | Profit on 2025 alone, without the risk penalty |
| Evaluaciones | Average number of fitness evaluations used |
| Tiempo(s) | Average wall-clock time per run |

The program also writes `resultados_boxplot.csv` to the working directory with one `algorithm,fitness` line per run (random search is left out), ready to plot as a box plot. Console output and a few code comments are in Spanish.

## Parameter files

Plain `key value` text, one pair per line:

```
filename_2015_2024 ./data/split_data/ibex_35_2015_2024.csv
filename_2025      ./data/split_data/ibex_35_2025.csv
lo 0.005          # minimum non-zero weight
hi 0.08           # maximum weight
seed 42           # base seed
evals_greedy 1    evals_random 10000    evals_ls 100000
pop_size 100      max_evals 10000       pc 0.8    pm 0.1
```

`pop_size`, `pc` and `pm` (population size, crossover and mutation probabilities) only affect the memetic algorithm. Edit these values to run your own experiments.

## Data

`data/split_data/` holds the CSV files the program reads: one row per trading day, one column per ticker, values are **daily simple returns** (the code turns them into log-returns internally). `data/original_complete_data/` has the full 2015–2025 series each split was cut from.

## Where things are

<details>
<summary>File map</summary>

```
data/            return series (full and split by year)
exe_params/      one parameter file per dataset
src/
├── main.cpp     reads params, runs every algorithm 50 times, prints stats
├── common/      base classes (Problem, MH, solution types) and random.hpp
├── inc/         headers: one per algorithm, plus portfolioproblem.h
├── src/         implementations
└── LEEME.md     file-by-file description of the sources (in Spanish)
```

</details>

## License

The code is released under the GNU GPL v3 (see `LICENSE`). `src/common/random.hpp` is the [effolkronium/random](https://github.com/effolkronium/random) library, used under the MIT license, whose notice is kept in the file header.
