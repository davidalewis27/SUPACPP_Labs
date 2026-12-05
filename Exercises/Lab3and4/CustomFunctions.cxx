// CustomFunctions.cxx
// As part of the SUPACPP Course 2026
// Assignment #2
// Author: David Lewis
// Date (last modified): 05/12/2026

#include <iostream>  // I/O
#include <vector>    // Vectors
#include <string>    // Strings
#include <fstream>
#include <cmath>
#include "CustomFunctions.h"
#include "FiniteFunctions.h"

bool read_data_from_file(const std::string& file, std::vector<double>& data) 
                              {
    std::ifstream data_file;
    std::string line;
    std::string xi;

    // Open the file
    data_file.open(file);
    // Check the file is correctly opened
    // Otherwise, return false to be caught back in main
    if (!data_file.is_open()) {
        std::cout << "Error in opening file: " << file << std::endl;
        return false;
    }
    else {
        std::cout << "File: " << file << " opened successfully" << std::endl;
    }

    // read first line, assume this is header
    std::getline(data_file, line);

    while (std::getline(data_file, xi)) {         
        data.push_back( {std::stod(xi)} );

    }    

    // Close the file
    data_file.close();
    std::cout << "File: " << file << " closed" << "\n" << std::endl;

    return true;
}


// NormalDistriubtion
// Define Class, inheriting from FiniteFunction
NormalDistribution::NormalDistribution(double range_min, double range_max, std::string outfile, double mu, double sigma)
  : FiniteFunction(range_min, range_max, outfile) {
  m_mu = mu;
  m_sigma = sigma;
}
// actual function for the distribution
double NormalDistribution::normal(double x) {
    double z = ( x - m_mu ) / m_sigma; 
    // M_PI, sqrt, and exp from cmath
    return 1.0 / (m_sigma * std::sqrt(2.0 * M_PI)) * std::exp(-0.5 * z * z);

}
// override the calling
double NormalDistribution::callFunction(double x){ return this->normal(x); }
// override printing information
void NormalDistribution::printInfo(){
  FiniteFunction::printInfo();
  // write mean and std of dist to temrinal
  std::cout << "mu: " << m_mu << ", sigma: " << m_sigma << std::endl;
}
// Destructor
NormalDistribution::~NormalDistribution() = default;




// CauchyLorentzDistribution
// Define Class, inheriting from FiniteFunction
CauchyLorentzDistribution::CauchyLorentzDistribution(double range_min, double range_max, std::string outfile, double x0, double gamma)
  : FiniteFunction(range_min, range_max, outfile) {
  m_gamma = gamma;
  m_x0 = x0;
}
// actual function for the distribution
double CauchyLorentzDistribution::normal(double x) {
    double z = ( x - m_x0 ) / m_gamma; 
    // M_PI, sqrt, and exp from cmath
    return 1 / ( (M_PI * m_gamma) * (1 + std::pow(z,2) ) );
}

// override the calling
double CauchyLorentzDistribution::callFunction(double x){ return this->normal(x); }
// override printing information
void CauchyLorentzDistribution::printInfo(){
  FiniteFunction::printInfo();
  // write mean and std of dist to temrinal
  std::cout << "gamma: " << m_gamma << ", x0: " << m_x0 << std::endl;
}
// Destructor
CauchyLorentzDistribution::~CauchyLorentzDistribution() = default;