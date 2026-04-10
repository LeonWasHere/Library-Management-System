/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: DateHandlerOperation.h
 * Description: C++ declaration file for the DateHandlerOperation class.
 * Provides methods for handling date logic used in transactions.
 */

// Prevents multiple inclusions of "DateHandlerOperation.h"
#ifndef DATEHANDLEROPERATION_H
#define DATEHANDLEROPERATION_H

#include <string> // For standard string utilities
#include <chrono> // For modern time operations (e.g., system_clock, time_point)

// Class that handles date operations for transactions
class DateHandlerOperation {
    public:
        // Returns the current system date in YYYY-MM-DD format
        static std::string getCurrentDate();

        // Calculates and returns a due date by adding daysToAdd to startDate
        static std::string calculateDueDate(const std::string &startDate, int daysToAdd);

        // Calculates and returns the difference in days between two dates
        static int getDayDifference(const std::string &startDate, const std::string &endDate);
};

#endif