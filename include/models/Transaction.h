/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: Transaction.h
 * Description: C++ declaration file for the Transaction concrete class.
 * Acts as the model interface for the system, which mirrors attributes of the Transaction table.
 */

// Prevents multiple inclusions of "Transaction.h"  
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string> // For standard string utilities

class Transaction {
    private:
        int transactionId;       // Stores the unique Transaction ID for database
        int memberId;            // Stores the unique Member ID for database (Foreign Key)
        int bookId;              // Stores the unique Book ID for database (Foreign Key)
        std::string borrowDate;  // Stores the borrow date of the Transaction
        std::string dueDate;     // Stores the due date of the Transaction
        std::string returnDate;  // Stores the return date of the Transaction
        double fee;              // Stores the fee of the Transaction

    public:
    // Parameterized Constructor

        // Constructs a Transaction object with the transaction ID, member ID, book ID, borrow date, due date, return date, and fee
        Transaction(int transactionId, int memberId, int bookId, const std::string &borrowDate, const std::string &dueDate, const std::string &returnDate, double fee);

    // Destructor

        // Destructs an Transaction object when it goes out of scope
        ~Transaction();

    // Encapsulation: Getters    

        // Returns the transaction ID of the Transaction
        int getTransactionId() const;

        // Returns the member ID of the Transaction
        int getMemberId() const;

        // Returns the book ID of the Transaction
        int getBookId() const;

        // Returns the borrow date of the Transaction
        std::string getBorrowDate() const;

        // Returns the due date of the Transaction
        std::string getDueDate() const;

        // Returns the return date of the Transaction
        std::string getReturnDate() const;

        // Returns the fee of the Transaction
        double getFee() const;

    // Encapsulation: Setters     

        // Sets the transaction ID for the Transaction
        void setTransactionId(int id);

        // Sets the member ID for the Transaction
        void setMemberId(int id);

        // Sets the book ID for the Transaction
        void setBookId(int id);

        // Sets the borrow date for the Transaction
        void setBorrowDate(const std::string &date);

        // Sets the return for the Transaction
        void setReturnDate(const std::string &date);

        // Sets the fee for the Transaction
        void setFee(double fee);
    
    // Regular Methods    

        // Displays the details of the Transaction object
        void displayDetails() const;

        // Returns the string version of the Transaction object
        std::string toString() const;
};

#endif