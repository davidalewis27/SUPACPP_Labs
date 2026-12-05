// CustomFunctions.cxx
// As part of the SUPACPP Course 2026
// Assignment #2
// Author: David Lewis
// Date (last modified): 05/12/2026

#include <iostream>  // I/O
#include <vector>    // Vectors
#include <string>    // Strings
#include <fstream>
#include "CustomFunctions.h"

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