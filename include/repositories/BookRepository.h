/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: BookRepository.h
 * Description: C++ declaration file for the BookRepository class.
 * Provides methods to wrap database operations for the Book table.
 */

// Prevents multiple inclusions of "BookRepository.h" 
#ifndef BOOKREPOSITORY_H
#define BOOKREPOSITORY_H

// User-defined Header File 
#include "../models/Book.h"
#include "../models/EBook.h"
#include "../models/ReferenceBook.h"
#include "../models/RegularBook.h"
#include "../operations/DatabaseHandlerOperation.h"

#include <vector> // For storing and returning collections of Book objects

// Class that creates the Book table and manages its entries in the database
class BookRepository {
    private:
        // Creates the correct subclass based on Book type and child attribute
        Book *createBookFromRow(char **argv);

    public:
        // Creates Book table if it does not exist
        void createTable();

        // C - Creates a new Book entry
        bool addBook(const Book &book, const std::string &bookType, const std::string &childAttribute);

        // R - Reads all Book entries
        std::vector<Book*> getAllBooks();

        // R - Reads a Book entry by ID
        Book *getBookById(int id);

        // U - Updates a Book entry by ID
        bool updateBookById(int id, const Book &book, const std::string &bookType, const std::string &childAttribute);

        // D - Deletes a Book entry by ID
        bool deleteBookById(int id);

        /**
         * TODO: Implements a search function that finds books by keyword (title, author, genre)
         */
};

#endif