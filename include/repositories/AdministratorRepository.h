/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: AdministratorRepository.h
 * Description: C++ declaration file for the AdministratorRepository class.
 * Provides methods to wrap database operations for the Administrator table.
 */

// Prevents multiple inclusions of "AdministratorRepository.h" 
#ifndef ADMINISTRATORREPOSITORY_H
#define ADMINISTRATORREPOSITORY_H

// User-defined Header File  
#include "../models/Administrator.h"
#include "../operations/DatabaseHandlerOperation.h"

// Class that creates the Administrator table and manages its entries in the database
class AdministratorRepository {
    public:
        // Creates Administrator table if it does not exist
        void createTable();

        // C - Creates a new Administrator entry
        bool addAdministrator(const Administrator &admin);

        /**
         * TODO: R - Reads an Administrator entry by ID
         */

        /**
         * TODO: U - Updates an Administrator entry by ID
         */

        /**
         * TODO: D - Deletes an Administrator entry by ID
         */

        // Authenticates Administrator using username and password
        bool authenticateAdministrator(const std::string &username, const std::string &password);
};

#endif