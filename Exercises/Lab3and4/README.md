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

At each parameter prompt, press Enter to accept the default. Invalid parameters are rejected with an error message.

For each function, `analyse()`:
1. calculates the integral over [−10, 10] using 10000 divisions
2. prints the range, parameters, and integral
3. draws 2500 Metropolis samples (proposal width 2.5, after 250 burn-in steps) and prints the acceptance rate
4. plots the normalised function, the mystery data and the sampled data

## Results

### Identifying the distributions

- MysteryData04041: Normal Distribution, ($\mu$ = 2, $\sigma$ = 1) 
- MysteryData16016: Cauchy Lorentz, ($x_0$ = 3, $\gamma$ = 0.5)
- MysteryData14353: Cauchy Lorentz, ($x_0$ = 1, $\gamma$ = 2)
- MysteryData02400: Normal Distribution, ($\mu$ = 0, $\sigma$ = 3) 
- MysteryData01212: Normal Distribution, ($\mu$ = -1, $\sigma$ = 2) 
- MysteryData12242: Cauchy Lorentz, ($x_0$ = -1, $\gamma$ = 1.5)
- MysteryData23201: Crystal Ball, ($\bar{x}$ = 1, $\sigma$ = 2, $n$ = 2.1, $\alpha$ = 0.5)
- MysteryData24212: Crystal Ball, ($\bar{x}$ = 2, $\sigma$ = 2, $n$ = 2, $\alpha$ = 0.5)


### Metropolis sampling: choice of proposal width
Option 5 samples the Normal(2, 1) with a range of proposal widths. Each run uses 2500 samples after 250 burn-in steps. Values vary slightly between runs because the random seed is not fixed.

| Width | Acceptance rate | Sample mean | Sample SD |
|---|---|---|---|
| 0.05 | 0.9772 | 2.95775 | 1.07729 |
| 0.5 | 0.8276 | 2.25244 | 1.02894 |
| 1 | 0.7088 | 2.04398 | 0.967006 |
| **2.5** | **0.4376** | **1.96257** | **0.991002** |
| 10 | 0.124 | 2.05051 | 1.02438 |
| 50 | 0.03 | 2.17042 | 1.13332 |

Algorithm works well when the proposal width is sensible.
- Too small (e.g 0.05): almost all steps accepted, chain is slow, sample mean not close to actual
- Too large (e.g 50): very few steps accepted, standard deviation larger than the actual 

A burn-in step was added to remove the effect of a poor starting point within the finite range [-10,10].

Plots MysteryData04041-normal-width-*.png show different widths.