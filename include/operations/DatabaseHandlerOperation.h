/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: DatabaseHandlerOperation.h
 * Description: C++ declaration file for the DatabaseHandlerOperation singleton class.
 * Wraps the SQLite database handler and exposes methods for other repository classes.
 * (Administrator, Book, Member, Transaction)
 */

// Prevents multiple inclusions of "DatabaseHandlerOperation.h"
#ifndef DATABASEHANDLEROPERATION_H
#define DATABASEHANDLEROPERATION_H

// User-defined Header File  
#include "../sqlite3.h"

#include <iostream>  // For standard input/output utilities
#include <string>    // For standard string utilities

// Singleton class that manages the SQLite database connection
class DatabaseHandlerOperation {
    private:
        sqlite3* dbHandler; // Stores raw SQLite database handler

    // Default Constructor (private)

        // Constructs a DatabaseHandlerOperation object
        DatabaseHandlerOperation();

    // Copy Constructor (private)
    
        // Deletes copy constructor to enforce singleton
        DatabaseHandlerOperation(const DatabaseHandlerOperation&) = delete;

    // Destructor (private)

        // Destructs an DatabaseHandlerOperation object when it goes out of scope
        ~DatabaseHandlerOperation();

    // Assignment Operator (private)    
        
        // Deletes assignment operator to enforce singleton
        DatabaseHandlerOperation& operator=(const DatabaseHandlerOperation&) = delete;

    public:
        // Returns a single instance (singleton accessor)
        static DatabaseHandlerOperation& getInstance();

        // Checks if database connection is active
        bool isConnected() const;

        // Exposes raw SQLite handler for repository use
        sqlite3* getDBHandler();
};

#endif