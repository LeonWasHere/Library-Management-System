/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: InputHandlerOperation.cpp
 * Description: C++ implementation file for the InputHandlerOperation class.
 * Provides validation and input handling methods for the main() function.
 */

// User-defined Header File 
#include "../../include/operations/InputHandlerOperation.h"

#include <regex> // For validating email format using regular expressions (regex)

// Reads a full line from the input stream into a string
void InputHandlerOperation::readInputLine(std::istream &inputStream, std::string &output) {
	std::ws(inputStream); // Skips leading whitespace
	std::getline(inputStream, output);
}
		
// Prompts the user for input and ensures the response is not empty
std::string InputHandlerOperation::getRequiredInput(const std::string &prompt, const std::string &error) {
	std::string userInput;
	std::cout << prompt << ": ";
	readInputLine(std::cin, userInput); // Reads the full line of the input
	while (userInput.empty()) {
		std::cout << error << ": ";
		readInputLine(std::cin, userInput);
	}
	return userInput; // Returns the validated input
}

// Prompts the user to select one of the provided child attributes
std::string InputHandlerOperation::getSelection(const std::string &prompt, const std::vector<std::string> &options, const std::string &error) {
	std::string userInput;
	bool valid = false;

	// Loops until valid selection is made
	while (!valid) {
		std::cout << prompt << " ("; // Displays prompt with available options
		for (size_t i = 0; i < options.size(); i++) {
			std::cout << options[i];
			if (i < options.size() - 1) {
				std::cout << "/"; // Separates options with '\'
			}
		}
		std::cout << "): ";

		readInputLine(std::cin, userInput); // Reads user input

		// Checks if input matches one of the allowed options
		for (const auto &option : options) {
			if (userInput == option) {
				valid = true;
				break;
			}
		}
		// Displays error if input is invalid
		if (!valid) {
			std::cout << error << std::endl;
		}
	}
	return userInput; // Returns validated selection
}

// Converts a string to a double and validates that the entire string is numeric
double InputHandlerOperation::convertToDouble(const std::string& userInput) {
    try {
        size_t position; // Tracks how much of the string was parsed
        double number = std::stod(userInput, &position); // Attempts to convert string to double
        
        // Ensures no leftover characters remain after parsing
        if (position != userInput.length()) {
            throw std::invalid_argument("ERROR: Extra characters!");
        }
        return number; // Returns the parsed double
    } catch (...) {
        throw std::invalid_argument("ERROR: Invalid Input!"); // Handles parsing error
    }
}


// Prompts the user until a valid integer is entered.
int InputHandlerOperation::getValidatedInt(const std::string& prompt, const std::string& error) {
    while (true) {
        try {
            std::string input = getRequiredInput(prompt, error); // Gets input as string
            double value = convertToDouble(input); // Converts to double

            // Validates that value is positive and an integer
            if (value < 0 || value != static_cast<int>(value)) { 
                throw std::invalid_argument("ERROR: Invalid Input!\nValue must be a positive whole number.");
            }
            return static_cast<int>(value); // Returns validated integer
        } catch (const std::exception& ex) {
            std::cout << ex.what() << "\n"; // Displays error message
        }
    }
}


// Prompts the user until a valid email is entered.
std::string InputHandlerOperation::getValidatedEmail(const std::string &prompt, const std::string &error) {
	std::regex emailRegex(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)"); // Defines regex pattern
	std::string userInput;

	while (true) {
		userInput = getRequiredInput(prompt, error); // Gets input as string

		// Validates input against regex
		if (std::regex_match(userInput, emailRegex)) {
			return userInput; // Returns valid email
		} else {
			std::cout << error << std::endl; // Displays error message
		}
	}
}