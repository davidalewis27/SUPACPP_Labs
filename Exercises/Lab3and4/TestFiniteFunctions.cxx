// TestFiniteFunctions.cxx
// As part of the SUPACPP Course 2026
// Assignment #2
// Author: David Lewis
// Date (created): 05/12/2026
// Date (last modified): 05/12/2026

#include <iostream>  // I/O
#include <vector>    // Vectors
#include <string>    // Strings

#include "FiniteFunctions.h" // include FiniteFunctions
#include "CustomFunctions.h" // include other helper functions

int main()
{
    std::vector<double> data;
    std::string data_file = "Outputs/data/MysteryData04041.txt";
    FiniteFunction func(-10.0, 10.0, "invx");
    NormalDistribution normal_func(-10.0, 10.0, "normal", 2, 1);
    CauchyLorentzDistribution cl_func(-10.0, 10.0, "cauchy-lorentz", 2, 1);
    CrystalBallDistribution cb_func(-10.0, 10.0, "crystal-ball", 2, 1, 1.1, 1.1);
    
    read_data_from_file(data_file, data);
    // write_data(data,std::cout);

    func.plotFunction();          
    func.plotData(data, 50);      
    func.printInfo();      
    
    
    normal_func.plotFunction();          
    normal_func.plotData(data, 50);      
    normal_func.printInfo();      


    cl_func.plotFunction();          
    cl_func.plotData(data, 50);      
    cl_func.printInfo();    

    cb_func.plotFunction();          
    cb_func.plotData(data, 50);      
    cb_func.printInfo();    

    return 0;
};