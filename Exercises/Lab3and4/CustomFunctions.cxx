// CustomFunctions.cxx
// As part of the SUPACPP Course 2026
// Assignment #2
// Author: David Lewis
// Date (last modified): 07/12/2026

#include <iostream>  // I/O
#include <vector>    // Vectors
#include <string>     // std::to_string
#include <fstream>
#include <cmath>
#include <random>
#include <stdexcept>  // std::invalid_argument
#include <limits>
#include <sstream>
#include <algorithm>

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
    // this is not the case here, oops
    // std::getline(data_file, line);

    while (std::getline(data_file, xi)) {         
        data.push_back( {std::stod(xi)} );

    }    

    // Close the file
    data_file.close();
    std::cout << "File: " << file << " closed" << "\n" << std::endl;

    return true;
}


void get_user_choice(int& user_choice) {

    std::string user_input;
    std::cout << "\n" << std::endl;
    std::cout << "Which task function would like to sample?" << std::endl;
    std::cout << "0 - Exit program" << std::endl;
    std::cout << "1 - Inverse" << std::endl;
    std::cout << "2 - Normal" << std::endl;
    std::cout << "3 - Cauchy-Lorentz" << std::endl;
    std::cout << "4 - Crystal Ball" << std::endl;
    std::cout << "5 - Normal(2,1) testing" << std::endl;

    // Keep asking until a valid integer is entered
    while (!(std::cin >> user_choice)) {
        if (std::cin.eof()) {
            std::cout << "End of input, exiting." << std::endl;
            user_choice = 0;
            return;   
        }
        else {
            std::cout << "Invalid integer choice, please try again" << std::endl;
            std::cin.clear();                   // reset the fail state
            std::string discard;
            std::getline(std::cin, discard);    // throw away the rest of the bad line
        }   
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

void analyse(FiniteFunction& func, std::vector<double>& data, int n_div, int n_bins, double width, int n_sample, int n_burn) {
  func.integral(n_div);
  func.printInfo();
  func.plotFunction();
  func.plotData(data, n_bins);
  std::cout << std::endl;

  std::cout << "Performing Metropolis sampling" << std::endl;
  std::cout << "Burning " << n_burn << " steps then sampling " << n_sample <<  " steps" << std::endl;
  std::vector<double> samples = func.metropolis_sample(n_sample, width, n_burn);
  // write_data(samples, std::cout, 10);      // print first 10
  func.plotData(samples, n_bins, false);   // add sampled data to the plot
  std::cout << "Acceptance rate: " << func.acceptanceRate() << std::endl;
}

double get_param(const std::string& name, double default_val) {
    std::string line;
    while (true) {
        std::cout << name << " [default " << default_val << "]: ";
        if (!std::getline(std::cin, line) || line.empty()) return default_val;
        try {
            size_t pos;
            double v = std::stod(line, &pos);
            if (line.find_first_not_of(" \t", pos) == std::string::npos) return v;
        } catch (const std::exception&) {}
        std::cout << "Not a valid number, try again." << std::endl;
    }
}    


// NormalDistriubtion
// Define Class, inheriting from FiniteFunction
NormalDistribution::NormalDistribution(double range_min, double range_max, std::string outfile, double mu, double sigma)
  : FiniteFunction(range_min, range_max, outfile) {
  if (!(sigma > 0.0)) {
      throw std::invalid_argument("CrystalBall: sigma must be > 0 (got " + std::to_string(sigma) + ")");
  }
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
CauchyLorentzDistribution::CauchyLorentzDistribution(double range_min, double range_max, std::string outfile,
                                                     double x0, double gamma)
                                                    : FiniteFunction(range_min, range_max, outfile) {
  
  if (!(gamma > 0.0)) {
        throw std::invalid_argument("CauchyLorentz: gamma must be > 0 (got " + std::to_string(gamma) + ")");
    }
  m_gamma = gamma;
  m_x0 = x0;
}
// actual function for the distribution
double CauchyLorentzDistribution::cauchy_lorentz(double x) {
    double z = ( x - m_x0 ) / m_gamma; 
    // M_PI, sqrt, and exp from cmath
    return 1 / ( (M_PI * m_gamma) * (1 + std::pow(z,2) ) );
}

// override the calling
double CauchyLorentzDistribution::callFunction(double x){ return this->cauchy_lorentz(x); }
// override printing information
void CauchyLorentzDistribution::printInfo(){
  FiniteFunction::printInfo();
  // write mean and std of dist to temrinal
  std::cout << "gamma: " << m_gamma << ", x0: " << m_x0 << std::endl;
}
// Destructor
CauchyLorentzDistribution::~CauchyLorentzDistribution() = default;

// CrystalBallDistribution
// Define Class, inheriting from FiniteFunction
CrystalBallDistribution::CrystalBallDistribution(double range_min, double range_max, std::string outfile, 
                                                 double xbar, double sigma, double n, double alpha)
                                                 : FiniteFunction(range_min, range_max, outfile) {

  // Check inputs are meet correct conditions, throw exception if not
  if (!(sigma > 0.0)) {
      throw std::invalid_argument("CrystalBall: sigma must be > 0 (got " + std::to_string(sigma) + ")");
  }
  if (!(alpha > 0.0)) {
      throw std::invalid_argument("CrystalBall: alpha must be > 0 (got " + std::to_string(alpha) + ")");
  }
  if (!(n > 1.0)) {
      throw std::invalid_argument("CrystalBall: n must be > 1 (got " + std::to_string(n) + ")");
  }

  m_xbar = xbar;
  m_sigma = sigma;
  m_n = n;
  m_alpha = alpha;
  m_alphasq = std::pow(m_alpha,2);
  m_A = std::pow(m_n/m_alpha, m_n) * std::exp(-m_alphasq/2.0);
  m_B = (m_n/m_alpha) - m_alpha;
  m_C = (m_n/m_alpha) * ( 1/(m_n-1.0) ) * std::exp(-m_alphasq/2.0);
  m_D = std::sqrt(M_PI/2.0) * (1.0 + std::erf(m_alpha/std::sqrt(2.0)) );
  m_N = 1/ ( m_sigma* (m_C + m_D) ); 
}
// actual function for the distribution
double CrystalBallDistribution::crystal_ball(double x) {
    double z = ( x - m_xbar ) / m_sigma; 
    double zsq = std::pow(z,2);
    // M_PI, pow, sqrt, exp, erf from cmath
    // alpha > 0, dropping abs
    if (z > -m_alpha) {
      return m_N * std::exp(- zsq/2.0);
    }
    else {
      return m_N * m_A * std::pow((m_B - z), -m_n);
    };
}
// override the calling
double CrystalBallDistribution::callFunction(double x){ return this->crystal_ball(x); }
// override printing information
void CrystalBallDistribution::printInfo(){
  FiniteFunction::printInfo();
  // write params to terminal
  std::cout << "xbar: " << m_xbar << std::endl;
  std::cout << "sigma: " << m_sigma << std::endl;
  std::cout << "n: " << m_n << std::endl;
  std::cout << "alpha: " << m_alpha << std::endl;
  std::cout << "A: " << m_A << std::endl;
  std::cout << "B: " << m_B << std::endl;
  std::cout << "C: " << m_C << std::endl;
  std::cout << "D: " << m_D << std::endl;
  std::cout << "N: " << m_N << std::endl;


}
// Destructor
CrystalBallDistribution::~CrystalBallDistribution() = default;


std::string width_label(double w) {
    std::ostringstream ss;
    ss << w;
    std::string s = ss.str();
    std::replace(s.begin(), s.end(), '.', 'p');
    return s;
}