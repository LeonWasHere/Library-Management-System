/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: PremiumMember.cpp
 * Description: C++ implementation file for the child class PremiumMember used in the Library Management System.
 * Inherits from the abstract base class Member (which has generic and member-specific pure virtual methods).
 * Implements polymorphic methods to identify the member type and display details.
 */

// User-defined Header File 
#include "../../include/models/PremiumMember.h"
#include "../../include/operations/DateHandlerOperation.h"


#include <iostream>   // For standard input/output utilities
#include <algorithm>  // For standard algorithms such as remove_if

/**
 * Parameterized Constructor:
 * --------------------------
 * Constructs a PremiumMember object with the member ID, name, address, and contact info.
 * Uses initializer list to initialize attributes.
 */
PremiumMember::PremiumMember(int memberId, const std::string &name, const std::string &address, const std::string &contactInfo)
    : Member(memberId, name, address, contactInfo) {}
		
/**
 * Destructor:
 * -----------
 * Destructs a PremiumMember object when it goes out of scope.
 * Shows cleanup of derived class during destruction.
 * Debug message commented out for developer use.
 */
PremiumMember::~PremiumMember() {
    // std::cout << "PremiumMember object was deleted." << std::endl;
}

// Overridden Methods (Member)

// Returns the type in string format for display
std::string PremiumMember::getType() const {
    return "PremiumMember";
}

// Returns the string version of the PremiumMember object
std::string PremiumMember::toString() const {
    return std::to_string(memberId) + ", " + name + ", " + address + ", " + contactInfo;
}

// Displays the details of the PremiumMember object
void PremiumMember::displayDetails() const {
    std::cout << "[Premium Member]\nID: " << memberId <<
	"\nName: " << name <<
	"\nAddress: " << address <<
	"\nContact Info: " << contactInfo << std::endl;

    if (!borrowedBookIds.empty()) {
        std::cout << "Borrowed Books (IDs): ";
        for (int id : borrowedBookIds) {
            std::cout << id << " ";
        }
        std::cout << std::endl;
    }
}

// Returns boolean to indicate if the Member can borrow books
bool PremiumMember::canBorrow() const {
    return true;
}

// Calculates and returns the fees of the Member
double PremiumMember::calculateFees(const std::string &dueDate, const std::string &returnDate) const {
    int daysLate = DateHandlerOperation::getDayDifference(dueDate, returnDate);
    double lateFee = (daysLate > 0) ? daysLate * 0.50 : 0.0; // $0.50 daily
    double premiumFee = 5.0; // monthly
    return lateFee + premiumFee;
}

// Returns boolean to indicate if the Member is upgradeable to PremiumMember
bool PremiumMember::upgradeableToPremium() const {
    return false;
}

// Returns boolean to indicate if the Member is upgradeable to FreeMember
bool PremiumMember::downgradeableToFree() const {
    return borrowedBookIds.empty(); // Prevents downgrading to FreeMember with borrowed books
}

// PremiumMember-Specific Methods

// Adds book ID from borrowed list (borrowing event)
void PremiumMember::addBorrowedBook(int bookId) {
    borrowedBookIds.push_back(bookId);
}

// Removes book ID from borrowed list (returning event)
void PremiumMember::returnBorrowedBook(int bookId) {
    borrowedBookIds.erase(
        std::remove_if(borrowedBookIds.begin(), borrowedBookIds.end(), [bookId](int id) {return id == bookId; }), 
        borrowedBookIds.end()
    );
}

// Returns all borrowed book IDs
const std::vector<int> &PremiumMember::getBorrowedBooks() const {
    return borrowedBookIds;
}