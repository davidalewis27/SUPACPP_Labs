// TestFiniteFunctions.cxx
// As part of the SUPACPP Course 2026
// Assignment #2
// Author: David Lewis
// Date (created): 05/12/2026
// Date (last modified): 11/12/2026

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
    bool running = true;
    int user_choice;
    
    if (!read_data_from_file(data_file, data)) {
        return -1;
    }
    
    // Loop over normal dist widths
    // for testing with MysteryData04041 specifically
    while (running) {
        get_user_choice(user_choice);
        switch (user_choice) {
            
            case 0: {
                std::cout << "Exiting." << std::endl;
                running = false;
            break;
    
            }
            case 1: {
                FiniteFunction invx(RANGE_MIN, RANGE_MAX, data_name+"-invx");
                analyse(invx, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);
                break;
            }
            case 2: {
                double mu = get_param("mu", 2.0);
                double sigma = get_param("sigma", 1.0);
                try {
                    NormalDistribution normal(RANGE_MIN, RANGE_MAX, data_name+"-normal", mu, sigma);  // mu, sigma
                    analyse(normal, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);
                } catch (const std::invalid_argument& e) {
                    std::cout << e.what() << std::endl;
                }
                break;
            }
            case 3: {
                double x0 = get_param("x0", 2.0);
                double gamma = get_param("gamma", 1.0);
                try {
                    CauchyLorentzDistribution cauchy(RANGE_MIN, RANGE_MAX, data_name+"-cauchy-lorentz", x0, gamma);  // x0, gamma
                    analyse(cauchy, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);
                } catch (const std::invalid_argument& e) {
                    std::cout << e.what() << std::endl;
                }
                break;
            }
            case 4: {
                double xbar = get_param("xbar", 2.0);
                double sigma = get_param("sigma", 1.0);
                double n  = get_param("n", 3.0);
                double alpha = get_param("alpha", 1.5);
                try {
                    CrystalBallDistribution crystal(RANGE_MIN, RANGE_MAX, data_name+"-crystal-ball", xbar, sigma, n, alpha); // xbar, sigma, n, alpha
                    analyse(crystal, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);
                } catch (const std::invalid_argument& e) {
                    std::cout << e.what() << std::endl;
                }
                break;
            }
            case 5: {
                // Candidate distributions
                FiniteFunction invx(RANGE_MIN, RANGE_MAX, data_name+"-invx");
                NormalDistribution normal(RANGE_MIN, RANGE_MAX, data_name+"-normal", 2.0, 1.0);  // mu, sigma
                CauchyLorentzDistribution cauchy(RANGE_MIN, RANGE_MAX, data_name+"-cauchy-lorentz", 2.0, 1.0);  // x0, gamma
                CrystalBallDistribution crystal(RANGE_MIN, RANGE_MAX, data_name+"-crystal-ball", 2.0, 1.0, 3.0, 1.5); // xbar, sigma, n, alpha

                analyse(invx, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);
                analyse(normal, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);
                analyse(cauchy, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);
                analyse(crystal, data, NDIV, NBINS, SAMPLEW, NSAMPLE, NBURN);

                std::vector<double> widths = {0.05, 0.5, 1.0, 2.5, 10.0, 50.0};
                std::cout << "width  acceptance  sample_mean  sample_std" << std::endl;
                for (double w : widths) {
                    NormalDistribution norm(RANGE_MIN, RANGE_MAX, data_name+"-normal-width-"+width_label(w), 2.0, 1.0);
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
                break;
            }
        }
    }


    return 0;
};
