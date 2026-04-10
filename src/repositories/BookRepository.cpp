/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: BookRepository.cpp
 * Description: C++ implementation file for the BookRepository class.
 * Provides methods to wrap database operations for the Book table.
 */

// User-defined Header File 
#include "../../include/repositories/BookRepository.h"

#include <iostream> // For standard input/output utilities

/**
 * TODO: Implement prepared statements - RISK OF SQL INJECTION
 */

// Defines schema for the Book table
void BookRepository::createTable() {
    const char *createTableSQL = 
        "CREATE TABLE IF NOT EXISTS Book ("
        "bookId INTEGER PRIMARY KEY AUTOINCREMENT, "
        "isbn TEXT NOT NULL UNIQUE, "
        "title TEXT NOT NULL, "
        "author TEXT NOT NULL, "
        "genre TEXT, "
        "publishedDate TEXT, "
        "publisherDetails TEXT, "
        "bookType TEXT NOT NULL, "
        "childAttribute TEXT);";

    // Executes SQL statement to create table
    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        createTableSQL,                                          // SQL command
        nullptr,                                                 // No callback
        nullptr,                                                 // No callback data
        &errorMessage                                            // Captures error message
    );

    // Handles erros if table creation fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot create Book table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
    }
}

// Adds a new Book entry
bool BookRepository::addBook(const Book &book, const std::string &bookType, const std::string &childAttribute) {

    // Builds SQL insert statement using Book object values
    std::string insertSQL =
        "INSERT INTO Book(isbn, title, author, genre, publishedDate, publisherDetails, bookType, childAttribute) VALUES ('" +
        book.getIsbn() + "', '" + book.getTitle() + "', '" + book.getAuthor() + "', '" + book.getGenre() + "', '" +
        book.getPublishedDate() + "', '" + book.getPublisherDetails() + "', '" + 
        bookType + "', '" + childAttribute + "');";
    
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
        std::cerr << "ERROR: Cannot insert into Book table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return false;
    }
    // Optionally captures new row ID and assign to book object
    // int newId = static_cast<int>(sqlite3_last_insert_rowid(dbHandler));
    // book.setId(newId);

    return true; // Returns true if insertion succeeds
}

// Creates the correct subclass based on book type and child attribute
Book *BookRepository::createBookFromRow(char **argv) {
    // argv[0] = bookId, argv[1] = isbn, argv[2] = title,
    // argv[3] = author, argv[4] = genre, argv[5] = publishedDate,
    // argv[6] = publisherDetails, argv[7] = bookType, argv[8] = childAttribute

    // Converts columns into usable types
    int id = argv[0] ? std::stoi(argv[0]) : 0;
    std::string bookType = argv[7] ? argv[7] : "";
    std::string childAttribute = argv[8] ? argv[8] : "";

    // Handles EBook type
    if (bookType == "EBook") {
        EBookFormat eBookFormat = EBookFormat::PDF; // Default case
        if (childAttribute == "EPUB") {
            eBookFormat = EBookFormat::EPUB;
        } else if (childAttribute == "MOBI") {
            eBookFormat = EBookFormat::MOBI;
        }
        // Builds and returns EBook object
        return new EBook(id, argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], eBookFormat);

    // Handles ReferenceBook type    
    } else if (bookType == "ReferenceBook") {
        ReferenceType referenceType = ReferenceType::HISTORICAL; // Default case
        if (childAttribute == "SCIENTIFIC") {
            referenceType = ReferenceType::SCIENTIFIC;
        } else if (childAttribute == "GEOGRAPHIC") {
            referenceType = ReferenceType::GEOGRAPHIC;
        } else if (childAttribute == "DICTIONARY") {
            referenceType = ReferenceType::DICTIONARY;
        }
        // Builds and returns ReferenceBook object
        return new ReferenceBook(id, argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], referenceType);

    // Handles RegularBook type    
    } else if (bookType == "RegularBook") {
        CoverType coverType = CoverType::HARD_COVER; // Default case
        if (childAttribute == "PAPERBACK") {
            coverType = CoverType::PAPERBACK;
        }
        // Builds and returns RegularBook object
        return new RegularBook(id, argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], coverType);
    }

    // Handles unknown type
    std::cerr << "ERROR: Unkown book type: '" << bookType << "'" << std::endl;
    return nullptr;
}

// Retrieves all books
std::vector<Book*> BookRepository::getAllBooks() {
    std::vector<Book*> books;
    std::string selectSQL = "SELECT * FROM Book;";

    // Defines callback to build Book objects from rows
    auto callback = [](void *data, int argc, char **argv, char **colNames) -> int {
        auto *books = static_cast<std::vector<Book*>*>(data);
        BookRepository repository;
        Book *book = repository.createBookFromRow(argv);
        if (book) {
            books->push_back(book); // Adds book to collection
        }
        return 0; // Continues iteration
    };

    // Executes SQL statement to fetch all rows
    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        selectSQL.c_str(),                                       // SQL command
        callback,                                                // Callback to process rows
        &books,                                                  // Passes vector as callback data
        &errorMessage                                            // Captures error message
    );

    // Handles errors if query fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot select from Book table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
    }
    return books; // Returns collection of books
}

// Retrieves one book by ID
Book *BookRepository::getBookById(int id) {
    std::string selectSQL = "SELECT * FROM Book WHERE bookId=" + std::to_string(id) + ";";

    Book *book = nullptr;
    char *errorMessage = nullptr;

    // Defines callback to build Book object from row 
    auto callback = [](void *data, int argc, char **argv, char **colNames) -> int {
        Book **ptrBook = static_cast<Book**>(data);
        BookRepository repository;
        *ptrBook = repository.createBookFromRow(argv); // Assigns created book
        return 0;
    };

    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        selectSQL.c_str(),                                       // SQL command
        callback,                                                // Callback to process row
        &book,                                                   // Passes pointer as callback data
        &errorMessage                                            // Captures error message
    );

    // Handles errors if query fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot fetch entry from Book table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage);
        return nullptr; // Returns nullptr if not found
    }
    return book; // Returns found book
}

// Updates one book by ID
bool BookRepository::updateBookById(int id, const Book &book, const std::string &bookType, const std::string &childAttribute) {
    sqlite3 *dbHandler = DatabaseHandlerOperation::getInstance().getDBHandler();

    // Builds SQL update statement
    std::string updateSQL = 
        "UPDATE Book SET "
        "isbn='" + book.getIsbn() + "', "
        "title='" + book.getTitle() + "', "
        "author='" + book.getAuthor() + "', "
        "genre='" + book.getGenre() + "', "
        "publishedDate='" + book.getPublishedDate() + "', "
        "publisherDetails='" + book.getPublisherDetails() + "', "
        "bookType='" + bookType + "', "
        "childAttribute='" + childAttribute +"' "
        "WHERE bookId=" + std::to_string(id) + ";";

    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        dbHandler,          // Uses singleton DB handler
        updateSQL.c_str(),  // SQL command
        nullptr,            // No callback
        nullptr,            // No callback data
        &errorMessage       // Captures error message
    );
    
    // Handles errors if update fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot update book: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return false;
    }

    // Checks if any row was actually updated
    if (sqlite3_changes(dbHandler) == 0) {
        return false;
    }

    return true; // Returns true if update succeeded
}

// Deletes one book by ID
bool BookRepository::deleteBookById(int id) {
    sqlite3 *dbHandler = DatabaseHandlerOperation::getInstance().getDBHandler();
    std::string deleteSQL = "DELETE FROM Book WHERE bookId=" + std::to_string(id) + ";";

    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        dbHandler,          // Uses singleton DB handler
        deleteSQL.c_str(),  // SQL command
        nullptr,            // No callback
        nullptr,            // No callback data
        &errorMessage       // Captures error message
    );

    // Handles errors if deletion fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot delete book: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return false;
    }

    // Checks if any row was deleted
    if (sqlite3_changes(dbHandler) == 0) {
        return false;
    }

    return true; // Returns true if deletion succeeded
}