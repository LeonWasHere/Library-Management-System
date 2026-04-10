/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: Administrator.cpp
 * Description: C++ implementation file for the Administrator class used in the Library Management System.
 * Provides methods through a contract for Book types that can be borrowed (e.g., EBook, RegularBook).
 */

// User-defined Header File
#include "../../include/models/Administrator.h"

/**
 * Parameterized Constructor:
 * --------------------------
 * Constructs an Administrator object with the administrator ID, username, and password.
 * Uses initializer list to initialize attributes.
 */
Administrator::Administrator(int administratorId, const std::string &username, const std::string &password) 
    : administratorId(administratorId), username(username), password(password) {}

/**
 * Destructor:
 * -----------
 * Destructs an Administrator object when it goes out of scope.
 * Debug message commented out for developer use.
 */
Administrator::~Administrator() {
    // std::cout << "Administrator object deleted." << std::endl;
}

// Encapsulation: Getters

// Returns the administrator ID of the Administrator
int Administrator::getAdministratorId() const {
    return administratorId;
}

// Returns the username of the Administrator
std::string Administrator::getUsername() const {
    return username;
}

// Returns the password of the Administrator
std::string Administrator::getPassword() const {
    return password;
}

// Encapsulation: Setters

// Sets the username for the Administrator
void Administrator::setUsername(const std::string &username) {
    this->username = username;
}

// Sets the password for the Administrator
void Administrator::setPassword(const std::string &password) {
    this->password = password;
}