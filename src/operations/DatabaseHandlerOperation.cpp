/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: DatabaseHandlerOperation.cpp
 * Description: C++ implementation file for the DatabaseHandlerOperation singleton class.
 * Wraps the SQLite database handler and exposes methods for other repository classes.
 * (Administrator, Book, Member, Transaction)
 */

// User-defined Header File
#include "../../include/operations/DatabaseHandlerOperation.h"

// Builds constructor that creates and opens a connection to the SQLite database
DatabaseHandlerOperation::DatabaseHandlerOperation() : dbHandler(nullptr) {

    // Checks if the database connection was successful
    int dbStatus = sqlite3_open("LibraryManagementSystem.db", &dbHandler);
    if (dbStatus != SQLITE_OK) {
        std::cerr << "ERROR: Cannot open database '" << sqlite3_errmsg(dbHandler) << "'!" << std::endl;
        sqlite3_close(dbHandler);  // Closes invalid connection
        dbHandler = nullptr;       // Assigns handler a nullptr for safety
    } else {
        std::cout << "Successfully connected to database!" << std::endl;
    }
}

// Cleans up destructor that closes the database connection
DatabaseHandlerOperation::~DatabaseHandlerOperation() {
    if (dbHandler) {
        sqlite3_close(dbHandler);
        std::cout << "INFO: Database connection closed!" << std::endl;
    }
}

// Returns a singleton instance of DatabaseHandlerOperation
DatabaseHandlerOperation& DatabaseHandlerOperation::getInstance() {
    static DatabaseHandlerOperation singletonInstance; // Created once and destroyed at program termination
    return singletonInstance;
}

// Checks if the database connection is valid
bool DatabaseHandlerOperation::isConnected() const {
    return dbHandler != nullptr;
}

// Returns the SQLite database handler pointer
sqlite3* DatabaseHandlerOperation::getDBHandler() {
    return dbHandler;
}