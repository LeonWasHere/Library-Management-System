/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: DateHandlerOperation.cpp
 * Description: C++ implementation file for the DateHandlerOperation class.
 * Provides methods for handling date logic used in transactions.
 */

// User-defined Header File
#include "../../include/operations/DateHandlerOperation.h"

#include <ctime>     // For working with C-style time structures
#include <iomanip>   // For parsing/formatting dates with get_time and put_time
#include <iostream>  // For standard input/output utilities
#include <sstream>   // For string stream utilities

// Parses string YYYY-MM-DD format into chrono::time_point
static std::chrono::system_clock::time_point parseDate(const std::string &dateString) {
    std::tm parsedTm = {}; // Initializes tm structure
    std::istringstream dateStream(dateString); // Creates stream from input string
    dateStream >> std::get_time(&parsedTm, "%Y-%m-%d"); // Attempts to parse into tm

    // Checks if parsing failed
    if (dateStream.fail()) {
        std::cerr << "ERROR: Invalid date format!\nExpected format is YYYY-MM-DD" << std::endl;
        return std::chrono::system_clock::now(); // Defaults to current time
    }
    // Converts parsed tm into time_point
    return std::chrono::system_clock::from_time_t(std::mktime(&parsedTm));
}

// Formats chrono::time_point into YYYY-MM-DD string
static std::string formatDate(const std::chrono::system_clock::time_point &timePoint) {
    std::time_t rawTime = std::chrono::system_clock::to_time_t(timePoint); // Converts to time_t
    std::tm localTime = *std::localtime(&rawTime); // Changes to local time

    std::ostringstream formattedStream; // Prepares output stream
    formattedStream << std::put_time(&localTime, "%Y-%m-%d"); // Formats as YYYY-MM-DD
    return formattedStream.str(); // Returns formatted string
}

// Returns the current system date in YYYY-MM-DD format
std::string DateHandlerOperation::getCurrentDate() {
    auto currentTimePoint = std::chrono::system_clock::now(); // Gets current time
    return formatDate(currentTimePoint); // Formats and returns as string
}

// Calculates and returns a due date by adding daysToAdd to startDate
std::string DateHandlerOperation::calculateDueDate(const std::string &startDate, int daysToAdd) {
    auto startTimePoint = parseDate(startDate); // Parses start date string
    auto dueTimePoint = startTimePoint + std::chrono::hours(24 * daysToAdd); // Adds days in hours
    return formatDate(dueTimePoint); // Formats and returns due date
}

 // Calculates and returns difference in days between two dates
int DateHandlerOperation::getDayDifference(const std::string &startDate, const std::string &endDate) {
    auto startTimePoint = parseDate(startDate); // Parses start date
    auto endTimePoint = parseDate(endDate); // Parses end date

    // Calculates difference in hours between two points
    auto differentHours = std::chrono::duration_cast<std::chrono::hours>(endTimePoint - startTimePoint).count();

    // Converts hours to day
    return static_cast<int>(differentHours / 24);
}