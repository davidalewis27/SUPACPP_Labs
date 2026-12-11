# SUPACPP Assignment 2 – Finite Functions and Metropolis Sampling
Author: David A. Lewis \
Date: 11/12/2026

## Files
- `FiniteFunctions.h` / `FiniteFunctions.cxx`: provided base class `FiniteFunction`, with these additions:
  - `integrate()`: Simpson's rule numerical integration (fixes the normalisation)
  - `metropolis_sample(N_sample, sigma, N_burn)`: a single Metropolis sampler, inherited by every distribution
  - `acceptanceRate()`: fraction of accepted moves in the last sampling run
- `CustomFunctions.h` / `CustomFunctions.cxx`: the three distributions that inherit from `FiniteFunction`, plus helper functions (data reading, user input, `analyse()`)
- `TestFiniteFunctions.cxx`: `main`, an interactive menu for testing each function
- `Makefile`: build rules
- `Outputs/data/*`: the mystery data used to identify the functions


## Build and run
The build requires `gnuplot-iostream.h` (expected in `../../GNUplot/`), Boost iostreams and gnuplot.

```bash
make                                         # compile
./TestFiniteFunctions                        # uses MysteryData04041 by default
./TestFiniteFunctions MysteryData02400       # or name another file in Outputs/data/
```


## Menu options
| Option | Action |
|---|---|
| 0 | Exit |
| 1 | Default function |
| 2 | Normal distribution (will ask for $\mu$, $\sigma$)|
| 3 | Cauchy-Lorentz distribution  (will ask for $x_0$, $\gamma$) |
| 4 | Crystal Ball distribution  (will ask for $\bar{x}$, $\sigma$, $n$, $\alpha$) |
| 5 | Run all four functions with default parameters, plus the Metropolis proposal-width study |