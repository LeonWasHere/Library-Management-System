/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: Administrator.h
 * Description: C++ declaration file for the Administrator concrete class.
 * Acts as the model interface for the system, which mirrors attributes of the Administrator table.
 */

// Prevents multiple inclusions of "Administrator.h" 
#ifndef ADMINISTRATOR_H
#define ADMINISTRATOR_H

#include <string> // For standard string utilities

// Class representing an administrator that interacts with the Library Management System
class Administrator {
    private:
        int administratorId;   // Stores the unique Administrator ID for database
        std::string username;  // Stores the username of the Administrator
        std::string password;  // Stores the password of the Administrator

    public:
    // Default Constructor

        // Constructs an Administrator object with the default keyword (explicit)
        Administrator() = default;

    // Parameterized Constructor

        // Constructs an Administrator object with the administrator ID, username, and password
        Administrator(int administratorId, const std::string &username, const std::string &password);

    // Destructor    

        // Destructs an Administrator object when it goes out of scope
        ~Administrator();

    // Encapsulation: Getters    

        // Returns the administrator ID of the Administrator
        int getAdministratorId() const;

        // Returns the username of the Administrator
        std::string getUsername() const;

        // Returns the password of the Administrator
        std::string getPassword() const;

    // Encapsulation: Setters    

        // Sets the username for the Administrator
        void setUsername(const std::string &username);

        // Sets the password for the Administrator
        void setPassword(const std::string &password);

        /**
         * TODO: Implement method to hash plain text password
         */
};

#endif