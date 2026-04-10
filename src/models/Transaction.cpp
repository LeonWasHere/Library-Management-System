/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: Transaction.h
 * Description: C++ declaration file for the Transaction concrete class.
 * Provides methods for the login feature of the Library Managment System.
 */

// User-defined Header File 
#include "../../include/models/Transaction.h"

#include <iostream> // For standard input/output utilities

/**
 * Parameterized Constructor:
 * --------------------------
 * Constructs a Transaction object with the transaction ID, member ID, book ID, borrow date, due date, return date, and fee.
 * Uses initializer list to initialize attributes.
 */
Transaction::Transaction(int transactionId, int memberId, int bookId, const std::string &borrowDate, const std::string &dueDate, const std::string &returnDate, double fee)
    : transactionId(transactionId), memberId(memberId), bookId(bookId), borrowDate(borrowDate), dueDate(dueDate), returnDate(returnDate), fee(fee) {}

/**
 * Destructor:
 * -----------
 * Destructs an TRansaction object when it goes out of scope.
 * Debug message commented out for developer use.
 */
Transaction::~Transaction() {
    // std::cout << "Transaction object was deleted." << std::endl;
}

// Encapsulation: Getters    

// Returns the transaction ID of the Transaction
int Transaction::getTransactionId() const {
    return transactionId;
}

// Returns the member ID of the Transaction
int Transaction::getMemberId() const {
    return memberId;
}

// Returns the book ID of the Transaction
int Transaction::getBookId() const {
    return bookId;
}

// Returns the borrow date of the Transaction
std::string Transaction::getBorrowDate() const {
    return borrowDate;
}

// Returns the due date of the Transaction
std::string Transaction::getDueDate() const {
    return dueDate;
}

// Returns the return date of the Transaction
std::string Transaction::getReturnDate() const {
    return returnDate;
}

// Returns the fee of the Transaction
double Transaction::getFee() const {
    return fee;
}

// Encapsulation: Setters     

// Sets the transaction ID for the Transaction
void Transaction::setTransactionId(int id) {
    this->transactionId = transactionId;
}

// Sets the member ID for the Transaction
void Transaction::setMemberId(int id) {
    this->memberId = memberId;
}

// Sets the book ID for the Transaction
void Transaction::setBookId(int id) {
    this->bookId = bookId;
}

// Sets the borrow date for the Transaction
void Transaction::setBorrowDate(const std::string &date) {
    this->borrowDate = borrowDate;
}

// Sets the return for the Transaction
void Transaction::setReturnDate(const std::string &date) {
    this->returnDate = returnDate;
}

// Sets the fee for the Transaction
void Transaction::setFee(double fee) {
    this->fee = fee;
}

// Displays the details of the Transaction object
void Transaction::displayDetails() const {
    std::cout << "[Transaction]\nID:" << transactionId <<
	"\nMember ID: " << memberId <<
	"\nBook ID: " << bookId <<
    "\nBorrow Date: " << borrowDate <<
    "\nDue Date: " << dueDate <<
    "\nReturn Date: " << (returnDate.empty() ? "Not Returned" : returnDate) <<
	"\nFee: $" << fee << std::endl;
}

// Returns the string version of the Transaction object
std::string Transaction::toString() const {
    return std::to_string(transactionId) + ", " +
           std::to_string(memberId) + ", " +
           std::to_string(bookId) + ", " +
           borrowDate + ", " +
           dueDate + ", " +
           (returnDate.empty() ? "Not Returned" : returnDate) + ", " +
           std::to_string(fee);
}