// TestFiniteFunctions.cxx
// As part of the SUPACPP Course 2026
// Assignment #2
// Author: David Lewis
// Date (created): 05/12/2026
// Date (last modified): 07/12/2026

#include <iostream>  // I/O
#include <vector>    // Vectors
#include <string>    // Strings
#include <random>    // Random numbers
#include <filesystem>

#include "FiniteFunctions.h" // include FiniteFunctions
#include "CustomFunctions.h" // include other helper functions

int main(int argc, char* argv[])
{
    // Read in datafile from terminal
    // default to MysteryData04041.txt
    std::string data_arg = (argc > 1) ? argv[1] : "MysteryData04041";
    std::string data_name = std::filesystem::path(data_arg).stem().string();
    std::string data_file = "Outputs/data/" + data_name + ".txt";

    std::vector<double> data;

    const double RANGE_MIN = -10.0;
    const double RANGE_MAX = 10.0;
    const int NDIV = 10000;
    const int NBINS = 50;
    const int NSAMPLE = 2500;
    const int NBURN = 250;
    const double SAMPLEW = 2.5;
    
    read_data_from_file(data_file, data);

    // Candidate distributions
    FiniteFunction invx(RANGE_MIN, RANGE_MAX, "invx");
    NormalDistribution normal(RANGE_MIN, RANGE_MAX, "normal", 2.0, 1.0);  // mu, sigma
    CauchyLorentzDistribution cauchy(RANGE_MIN, RANGE_MAX, "cauchy-lorentz", 2.0, 1.0);  // x0, gamma
    CrystalBallDistribution crystal(RANGE_MIN, RANGE_MAX, "crystal-ball", 2.0, 1.0, 3.0, 1.5); // xbar, sigma, n, alpha

    analyse(invx, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);
    analyse(normal, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);
    analyse(cauchy, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);
    analyse(crystal, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);

    // std::vector<double> samples = normal.metropolis_sample(NSAMPLE, 1.0);
    // write_data(samples, std::cout, 10);   // prints the first 10 sampled points for checking
    // normal.plotData(samples, NBINS, false);

    // Loop over normal dist widths
    std::vector<double> widths = {0.05, 0.5, 1.0, 2.5, 10.0, 50.0};
    std::cout << "width  acceptance  sample_mean  sample_std" << std::endl;
    for (double w : widths) {
        NormalDistribution norm(RANGE_MIN, RANGE_MAX, "normal-width-"+width_label(w), 2.0, 1.0);
        norm.integral(NDIV);
        norm.plotFunction();
        norm.plotData(data, NBINS);

        std::vector<double> samples = norm.metropolis_sample(NSAMPLE, w, NBURN);
        norm.plotData(samples, NBINS, false);

        double mean = 0, var = 0;
        for (double s : samples) mean += s;
        mean /= samples.size();
        for (double s : samples) var += (s - mean) * (s - mean);
        double sd = std::sqrt(var / samples.size());

        std::cout << w << "  " << norm.acceptanceRate() << "  " << mean << "  " << sd << std::endl;
    }

    return 0;
};
