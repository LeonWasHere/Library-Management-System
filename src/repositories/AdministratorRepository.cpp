/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: AdministratorRepository.cpp
 * Description: C++ implementation file for the AdministratorRepository class.
 * Provides methods to wrap database operations for the Administrator table.
 */

// User-defined Header File   
#include "../../include/repositories/AdministratorRepository.h"

/**
 * TODO: Implement prepared statements - RISK OF SQL INJECTION
 */

// Defines schema for the Administrator table
void AdministratorRepository::createTable() {
    const char *createTableSQL = 
        "CREATE TABLE IF NOT EXISTS Administrator ("
        "administratorId INTEGER PRIMARY KEY AUTOINCREMENT, "
        "username TEXT NOT NULL UNIQUE, "
        "password TEXT NOT NULL);";

    // Executes SQL statement to create table
    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        createTableSQL,                                          // SQL command
        nullptr,                                                 // No callback
        nullptr,                                                 // No callback data
        &errorMessage                                            // Captures error message
    );

    // Handles errors if table creation fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot create Administrator table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
    }
}

// Adds a new Administrator entry
bool AdministratorRepository::addAdministrator(const Administrator &administrator) {

    // Builds SQL insert statement using Administrator object values
    std::string insertSQL = 
        "INSERT INTO Administrator(username, password) VALUES ('" +
        administrator.getUsername() + "', '" + administrator.getPassword() + "');";
    
    // Executes SQL statement to insert record
    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        insertSQL.c_str(),                                       // SQL command
        nullptr,                                                 // No callback
        nullptr,                                                 // No callback data
        &errorMessage                                            // Captures error message
    );

    // Handles errors if insertion fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot insert to Administrator table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return false;
    }
    return true; // Returns true if insertion suceeded
}

// Authenticates Administrator by username and password
bool AdministratorRepository::authenticateAdministrator(const std::string &username, const std::string &password) {
    bool isAuthenticated = false;

    // Builds SQL select statement to check credentials
    std::string selectSQL = 
        "SELECT * FROM Administrator WHERE username='" + username +
        "' AND password='" + password + "';";
    
    // Defines callback to set authentication flag if an entry is returned
    auto callback = [](void *data, int argc, char **argv, char **colNames) -> int {
        bool *authFlag = static_cast<bool*>(data);
        *authFlag = true; // Returns true if authentication succeedes
        return 0;
    };

    // Executes SQL statement to validate credentials
    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        selectSQL.c_str(),                                       // SQL command
        callback,                                                // Callback to set flag
        &isAuthenticated,                                        // Passes flag as callback data
        &errorMessage                                            // Captures error message
    );

    // Handles erros if query fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Authentication query failed: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
    }
    return isAuthenticated; // Returns authentication result
}