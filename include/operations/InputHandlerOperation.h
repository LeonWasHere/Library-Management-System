/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: InputHandlerOperation.h
 * Description: C++ declaration file for the InputHandlerOperation class.
 * Provides validation and input handling methods for the main() function.
 */

// Prevents multiple inclusions of "InputHandlerOperation.h" 
#ifndef INPUTHANDLEROPERATION_H
#define INPUTHANDLEROPERATION_H

#include <fstream>   // For handling file input/output utilities 
#include <iostream>  // For standard input/output utilities
#include <string>    // For standard string utilities
#include <vector>    // For storing and processing collections of options

// Class for input validation and handling
class InputHandlerOperation {
	public:
		// Reads a full line from the input stream into a string
		void readInputLine(std::istream &inputStream, std::string &output);
		
		// Prompts the user for input and ensures the response is not empty
		std::string getRequiredInput(const std::string &prompt, const std::string &error);

		// Prompts the user to select one of the provided options
		std::string getSelection(const std::string &prompt, const std::vector<std::string> &options, const std::string &error);

		// Converts a string to a double and validates that the entire string is numeric
		double convertToDouble(const std::string &userInput);

		// Prompts the user until a valid integer is entered
		int getValidatedInt(const std::string &prompt, const std::string &error);

		// Prompts the user untial a valid email is entered
		std::string getValidatedEmail(const std::string &prompt, const std::string &error);
};

#endif