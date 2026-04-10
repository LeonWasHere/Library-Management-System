/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: FreeMember.cpp
 * Description: C++ implementation file for the child class FreeMember used in the Library Management System.
 * Inherits from the abstract base class Member (which has generic and member-specific pure virtual methods).
 * Implements polymorphic methods to identify the member type and display details.
 */

// User-defined Header Files
#include "../../include/models/FreeMember.h"

#include <iostream> // For standard input/output utilities

/**
 * Parameterized Constructor:
 * --------------------------
 * Constructs a FreeMember object with the member ID, name, address, and contact info.
 * Uses initializer list to initialize attributes.
 */
FreeMember::FreeMember(int memberId, const std::string &name, const std::string &address, const std::string &contactInfo)
    : Member(memberId, name, address, contactInfo) {}

/**
 * Destructor:
 * -----------
 * Destructs a FreeMember object when it goes out of scope.
 * Shows cleanup of derived class during destruction.
 * Debug message commented out for developer use.
 */
FreeMember::~FreeMember() {
    // std::cout << "FreeMember object was deleted." << std::endl;
}

// Overridden Methods (Member)	

// Returns the type in string format for display
std::string FreeMember::getType() const {
    return "FreeMember";
}

// Returns the string version of the FreeMember object
std::string FreeMember::toString() const {
	return std::to_string(memberId) + ", " + name + ", " + address + ", " + contactInfo;
}

// Displays the details of the FreeMember object
void FreeMember::displayDetails() const {
	std::cout << "[Free Member]\nID: " << memberId <<
	"\nName: " << name <<
	"\nAddress: " << address <<
	"\nContact Info: " << contactInfo << std::endl;
}

// Returns boolean to indicate if the Member can borrow books
bool FreeMember::canBorrow() const {
    return false;
}

// Calculates and returns the fees of the Member
double FreeMember::calculateFees(const std::string &dueDate, const std::string &returnDate) const {
    return 0.0;
}

// Returns boolean to indicate if the Member is upgradeable to PremiumMember
bool FreeMember::upgradeableToPremium() const {
    return true;
}

// Returns boolean to indicate if the Member is upgradeable to FreeMember
bool FreeMember::downgradeableToFree() const {
    return false;
}