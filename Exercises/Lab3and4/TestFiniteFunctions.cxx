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
    std::string data_file = "Outputs/data/MysteryData02400.txt";
    FiniteFunction func(-10.0, 10.0, "invx");
    
    read_data_from_file(data_file, data);
    // write_data(data,std::cout);


    func.plotFunction();          
    func.plotData(data, 50);      
    func.printInfo();            


    return 0;
};