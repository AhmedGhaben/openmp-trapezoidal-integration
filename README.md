# OpenMP trapezoidal integration

A shared-memory C++ implementation of the composite trapezoidal rule for computing $\pi=\int_0^1 4/(1+x^2)\,dx$, comparing explicit critical sections against OpenMP's built-in reduction.

## Parallel design

Both methods use one million subintervals and distribute the interior points with an OpenMP work-sharing loop. The endpoints are added with half weights after the parallel region.

**Critical section:** each thread computes a private local sum and enters `#pragma omp critical` once to add it to the shared sum.

**Reduction:** `#pragma omp for reduction(+:sum)` provides private accumulators and lets the OpenMP runtime combine them. Neither implementation locks on every integrand evaluation.

The code warms up OpenMP before timing both methods with `omp_get_wtime()`; the critical method is always measured first. Ten repeated runs per thread count provide a median estimate. One trial was substantially slower than the others across every configuration, but it is retained in the raw data; medians reduce its influence.

## Results

![OpenMP speedup](graphs/speedup.png)

| Threads | Critical median (ms) | Reduction median (ms) | Critical speedup | Reduction speedup |
|---:|---:|---:|---:|---:|
| 1 | 10.403 | 10.397 | 1.000× | 1.000× |
| 2 | 5.211 | 5.204 | 1.996× | 1.998× |
| 3 | 3.476 | 3.474 | 2.993× | 2.993× |
| 4 | 2.618 | 2.610 | 3.974× | 3.984× |

![Median execution time](graphs/runtime.png)

Both methods approach ideal linear scaling, with 99.36% and 99.60% efficiency respectively at four threads. Their differences are small; this experiment does not establish a practically significant advantage for either method. Each result in the recorded data prints as 3.141592654, matching $\pi$ to nine decimal places.

## Build and run

```bash
g++ -fopenmp task4.cpp -o task4
OMP_DYNAMIC=FALSE ./task4
```

`bash benchmark.sh` repeats the experiment ten times and writes `results/new_benchmark.csv` without replacing the archived dataset. For SLURM, `sbatch Start_hw4.sh` requests four CPUs on one node. The benchmark script uses the original no-explicit-optimization compilation convention; compiler optimizations and hardware may change absolute timings.

## Files

- `task4.cpp`: final source, unchanged.
- `results/benchmark.csv`: all 40 recorded rows, containing both methods (80 timed method executions).
- `results/summary.csv`: medians, speedups and efficiencies.
- `graphs/`: regenerated plots from the archived data.

From the repository root, `python3 plot_results.py` regenerates the archived figures.
