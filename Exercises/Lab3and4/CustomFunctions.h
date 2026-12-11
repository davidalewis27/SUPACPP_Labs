// CustomFunctions.h
// As part of the SUPACPP Course 2026
// Assignment #2
// Author: David Lewis
// Date (last modified): 05/12/2026


#pragma once
#include <iostream>  // I/O
#include <vector>    // Vectors
#include <string>    // Strings
#include <fstream>
#include "FiniteFunctions.h"


bool read_data_from_file(const std::string& data_file, std::vector<double>& data);

void get_user_choice(int& user_choice);

// Generic function to run the analysis with different functions
void analyse(FiniteFunction& func, std::vector<double>& data, int n_div = 10000, int n_bins = 50, double width = 2.5, 
             int n_sample = 1000, int n_burn = 100);

double get_param(const std::string& name, double default_val);

// Class for a normal distribution
class NormalDistribution : public FiniteFunction {
    public:
        NormalDistribution(); // empty constructor
        NormalDistribution(double range_min, double range_max, std::string outfile, double mu, double sigma);
        ~NormalDistribution(); //Destructor
        double callFunction(double x) override;
        void printInfo() override;  


    private:
        double m_mu;
        double m_sigma;
        double normal(double x);
};


// Class for a Cauchy-Lorentz
class CauchyLorentzDistribution : public FiniteFunction {
    public:
        CauchyLorentzDistribution(); // empty constructor
        CauchyLorentzDistribution(double range_min, double range_max, std::string outfile, double x0, double gamma);
        ~CauchyLorentzDistribution(); //Destructor
        double callFunction(double x) override;
        void printInfo() override;  


    private:
        double m_gamma;
        double m_x0;
        double cauchy_lorentz(double x);
};

// Class for a Crystal Ball
class CrystalBallDistribution : public FiniteFunction {
    public:
        CrystalBallDistribution(); // empty constructor
        CrystalBallDistribution(double range_min, double range_max, std::string outfile, 
                                double xbar, double sigma, double n, double alpha);
        ~CrystalBallDistribution(); //Destructor
        double callFunction(double x) override;
        void printInfo() override;  


    private:
        double m_xbar;
        double m_sigma;
        double m_n;
        double m_alpha;
        double m_alphasq;
        double m_A;
        double m_B;
        double m_C;
        double m_D;
        double m_N;
        double crystal_ball(double x);
};


// --------------------------------
// Taken from Assignment #1
// --------------------------------
// Fallback: anything std::ostream knows how to print
template <typename T>
void print_item(std::ostream& out, const T& x) {
    out << x;
}

// Overload for pairs, since std::ostream can't print a std::pair
template <typename A, typename B>
void print_item(std::ostream& out, const std::pair<A, B>& p) {
    out << p.first << " " << p.second;
}

template <typename Container>
void write_data(const Container& data, std::ostream& out, int N = -1) {
    int count = 0;
    for (const auto& item : data) {
        if (N >= 0 && count++ >= N) break;
        print_item(out, item);
        out << "\n";
    }
}

// --------------------------------

std::string width_label(double w);