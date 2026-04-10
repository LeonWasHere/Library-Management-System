/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: TransactionRepository.h
 * Description: C++ declaration file for the TransactionRepository class.
 * Provides methods to wrap database operations for the Transaction table.
 */

// Prevents multiple inclusions of "TransactionRepository.h"  
#ifndef TRANSACTIONREPOSITORY_H
#define TRANSACTIONREPOSITORY_H

// User-defined Header File 
#include "../models/Transaction.h"
#include "../operations/DatabaseHandlerOperation.h"

#include <vector> // For storing and returning collections of Transaction objects

// Class that creates the Transaction table and manages its entries in the database
class TransactionRepository {
    private:
        // Creates Transaction object from database entry
        Transaction *createTransactionFromRow(char **argv);

    public:
        // Creates Transaction table if it does not exist
        void createTable();

        // Checks if a book can be borrowed by a Member
        bool canBorrowBook(int memberId, int bookId);
        
        // C - Creates a new Transaction entry (borrow event)
        bool addTransaction(const Transaction &transaction);

        // R - Reads all Transaction entries
        std::vector<Transaction*> getAllTransactions();

        // R - Reads a Transaction entry by ID
        Transaction *getTransactionById(int id);

        // U - Update Transaction by marking as returned and setting fee by ID
        bool setReturnDateAndFee(int id, const std::string &returnDate, double fee);

        // D - Deletes a Transaction entry by ID 
        bool deleteTransactionById(int id);

        // Calculates the total fees for a Member
        double getTotalFeesForMember(int memberId);

        // Gets IDs of currently late books for a member
        std::vector<int> getLateBooksIdsForMember(int memberId, const std::string &currentDate);
};

#endif