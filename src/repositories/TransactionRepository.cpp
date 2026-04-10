/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: TransactionRepository.cpp
 * Description: C++ implementation file for the TransactionRepository class.
 * Provides methods to wrap database operations for the Transaction table.
 */

// User-defined Header File 
#include "../../include/repositories/TransactionRepository.h"
#include "../../include/operations/DateHandlerOperation.h"


#include <iostream> // For standard input/output utilities
#include <ctime>    // For working with C-style time structures

// Defines schema for the Transaction table
void TransactionRepository::createTable() {
    const char *createTableSQL =
    "CREATE TABLE IF NOT EXISTS \"Transaction\" ("
    "transactionId INTEGER PRIMARY KEY AUTOINCREMENT, "
    "memberId INTEGER NOT NULL, "
    "bookId INTEGER NOT NULL, "
    "borrowDate TEXT NOT NULL, "
    "dueDate TEXT NOT NULL, "
    "returnDate TEXT, "
    "fee REAL DEFAULT 0.0, "
    "FOREIGN KEY(memberId) REFERENCES Member(memberId), "
    "FOREIGN KEY(bookId) REFERENCES Book(bookId));";

    // Executes SQL statement to create table 
    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        createTableSQL,                                          // SQL command
        nullptr,                                                 // No callback
        nullptr,                                                 // No callback data
        &errorMessage                                            // Captures error message
    );

    // Handles errors if table creation fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot create Transaction table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
    }
}

// Checks if a book can be borrowed
bool TransactionRepository::canBorrowBook(int memberId, int bookId) {
    int count = 0;

    // Builds SQL query to count transactions where the book is currently borrowed
    std::string selectSQL = 
        "SELECT COUNT(*) FROM \"Transaction\" "
        "WHERE bookId=" + std::to_string(bookId) +
        " AND (returnDate IS NULL OR returnDate='');";
    
    // Defines callback to capture query results into count variable
    auto callback = [](void *data, int argc, char **argv, char **colNames) -> int {
        int *count = static_cast<int*>(data);
        if (argv[0]) {
            *count = std::stoi(argv[0]); // Converts string result to integer
        }
        return 0;
    };

    // Executes SQL query
    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        selectSQL.c_str(),                                       // SQL command
        callback,                                                // Callback to process results
        &count,                                                  // Passes count variable as callback data
        &errorMessage                                            // Captures error message
    );

    // Handles errors if query fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Unable to verify borrow status: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return false;
    }
    return count == 0; // Returns if no active borrow exists
}

// Adds a new Transaction entry (borrow event)
bool TransactionRepository::addTransaction(const Transaction &transaction) {

    // Checks if the book is already borrowed before inserting a new transaction 
    if (!canBorrowBook(transaction.getMemberId(), transaction.getBookId())) {
        std::cerr << "INFO: Book ID " << transaction.getBookId() << " is already borrowed!" << std::endl;
        return false; // Prevents duplicate borrow entry
    }

    // Builds SQL insert statement using Transaction object values
    std::string insertSQL =
        "INSERT INTO \"Transaction\"(memberId, bookId, borrowDate, dueDate, returnDate, fee) VALUES ('" +
        std::to_string(transaction.getMemberId()) + "', '" +
        std::to_string(transaction.getBookId()) + "', '" +
        transaction.getBorrowDate() + "', '" +
        transaction.getDueDate() + "', '" +
        transaction.getReturnDate() + "', '" +
        std::to_string(transaction.getFee()) + "');";

    // Executes SQL insert statement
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
        std::cerr << "ERROR: Cannot insert into Transaction table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return false;
    }
    return true; // Returns true if insertion suceeded
}

// Creates Transaction object from row
Transaction *TransactionRepository::createTransactionFromRow(char **argv) {
    // argv[0] = transactionId, argv[1] = memberId, argv[2] = bookId,
    // argv[3] = borrowDate, argv[4] = dueDate, argv[5] = returnDate,
    // argv[6] = fee

    // Converts columns into usable types
    int id = argv[0] ? std::stoi(argv[0]) : 0;
    int memberId = argv[1] ? std::stoi(argv[1]) : 0;
    int bookId = argv[2] ? std::stoi(argv[2]) : 0;
    std::string borrowDate = argv[3] ? argv[3] : "";
    std::string dueDate = argv[4] ? argv[4] : "";
    std::string returnDate = argv[5] ? argv[5] : "";
    double fee = argv[6] ? std::stod(argv[6]) : 0.0;

    // Builds and returns new Transaction object with parsed values
    return new Transaction(id, memberId, bookId, borrowDate, dueDate, returnDate, fee);
}

// Retrieves all transactions
std::vector<Transaction*> TransactionRepository::getAllTransactions() {
    std::vector<Transaction*> transactions;
    std::string selectSQL = "SELECT * FROM \"Transaction\";";

     // Defines callback to build Transaction objects from rows
    auto callback = [](void *data, int argc, char **argv, char **colNames) -> int {
        auto *transactions = static_cast<std::vector<Transaction*>*>(data);
        TransactionRepository repository;
        Transaction *transaction = repository.createTransactionFromRow(argv);
        if (transaction) {
            transactions->push_back(transaction); // Adds transaction to collection
        }
        return 0; // Continues iteration
    };

    // Checks if the SQL statement was executed successfully
    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        selectSQL.c_str(),                                       // SQL command
        callback,                                                // Callback to process each row
        &transactions,                                           // Passes vector as vallback data
        &errorMessage                                            // Captures error message
    );

    // Handles error if query fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot select from Transaction table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
    }
    return transactions; // Returns collection of transactions
}

// Retrieves one transaction by ID
Transaction *TransactionRepository::getTransactionById(int id) {
    sqlite3 *dbHandler = DatabaseHandlerOperation::getInstance().getDBHandler();
    std::string selectSQL = "SELECT * FROM \"Transaction\" WHERE transactionId=" + std::to_string(id) + ";";

    Transaction *transaction = nullptr;
    char *errorMessage = nullptr;

     // Defines callback to build Transaction object from row
    auto callback = [](void *data, int argc, char **argv, char **colNames) -> int {
        Transaction **ptrTransaction = static_cast<Transaction**>(data);
        TransactionRepository repository;
        *ptrTransaction = repository.createTransactionFromRow(argv); // Assigns created Transaction
        return 0;
    };

    // Executes SQL query to fetch transaction by ID
    int result = sqlite3_exec( 
        dbHandler,          // Uses singleton DB handler
        selectSQL.c_str(),  // SQL command
        callback,           // Callback to proccess row
        &transaction,       // Passes pointer as callback data
        &errorMessage       // Captures error message
    );

    // Handles errors if query fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot fetch entry from Transaction table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return nullptr; // Returns nullptr if not found
    }
    return transaction; // Returns found transaction
}

// Updates (controlled) by marking transaction as returned
bool TransactionRepository::setReturnDateAndFee(int id, const std::string &returnDate, double fee) {
    sqlite3 *dbHandler = DatabaseHandlerOperation::getInstance().getDBHandler();

    // Builds SQL update statement to set returnDate and fee for a specific transaction
    std::string updateSQL = 
        "UPDATE \"Transaction\" SET "
        "returnDate='" + returnDate + "', "
        "fee='" + std::to_string(fee) + "' "
        "WHERE transactionId=" + std::to_string(id) + ";";

    // Executes SQL update statement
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
        std::cerr << "ERROR: Cannot mark transaction as returned: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return false;
    }
    return sqlite3_changes(dbHandler) > 0; // Return true if at least one row was updated
}

// Deletes one transaction by ID
bool TransactionRepository::deleteTransactionById(int id) {
    sqlite3 *dbHandler = DatabaseHandlerOperation::getInstance().getDBHandler();
    std::string deleteSQL = "DELETE FROM \"Transaction\" WHERE transactionId=" + std::to_string(id) + ";";

    // Executes SQL delete statement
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
        std::cerr << "ERROR: Cannot delete transaction: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return false;
    }
    return sqlite3_changes(dbHandler) > 0; // Returns true of at least one row was deleted
}

// Calculates the total fees for a member
double TransactionRepository::getTotalFeesForMember(int memberId) {
    double total = 0.0;

    // Builds SQL query to select all fee values for a given member
    std::string selectSQL = "SELECT fee FROM \"Transaction\" WHERE memberId=" + std::to_string(memberId) + ";";

    // Defines callback to process each row returned by the query
    auto callback = [](void *data, int argc, char **argv, char **colNames) -> int {
        double *total = static_cast<double*>(data);
        if (argv[0]) {
            *total += std::stod(argv[0]); // Converts string fee to double and adds to total
        }
        return 0;
    };

    // Executes SQL query to fetch fees
    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        selectSQL.c_str(),                                       // SQL command
        callback,                                                // No callback
        &total,                                                  // No callback data
        &errorMessage                                            // Captures error message
    );

    // Handles errors if query fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot calculate total fees: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
    }
    return total; // Returns accumulated total fees for the member
}

// Gets IDs of currently late books for a member
std::vector<int> TransactionRepository::getLateBooksIdsForMember(int memberId, const std::string &currentDate) {
    std::vector<int> lateBookIds; // Initializes container to hold IDs of late books

    // Builds SQL query to select bookId and dueDate for all active transactions
    std::string selectSQL = "SELECT bookId, dueDate FROM \"Transaction\" WHERE memberId=" + std::to_string(memberId) + " AND returnDate is NULL;";

    // Defines context struct to pass both vector and currentDate into callback
    struct Context {
        std::vector<int> *lateBookIds;  // Holds pointer to collection of late books
        std::string currentDate;        // Holds current data for comparison
    } ctx{&lateBookIds, currentDate}; 
    
    // Defines callback to process each row returned by the query
    auto callback = [](void *data, int argc, char **argv, char **colNames) -> int {
        auto *ctx = static_cast<Context*>(data);
        if (argv[0] && argv[1]) {
            int bookId = std::stoi(argv[0]);  // Converts bookId string to integer
            std::string dueDate = argv[1];    // Assigns dueDate string

            // Compares dueDate with currentDate using DateHandlerOperation
            int daysLate = DateHandlerOperation::getDayDifference(dueDate, ctx->currentDate);

            // Adds book ID to collection if book is overdue
            if (daysLate > 0) {
                ctx->lateBookIds->push_back(bookId);
            }
        }
        return 0; // Continues iteration
    };

    // Executes SQL query to fetch bookId and dueDate for active transactions
    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        selectSQL.c_str(),                                       // SQL command
        callback,                                                // Callback to process each row
        &ctx,                                                    // Passes context as callback data
        &errorMessage                                            // Captures error message
    );

    // Handles errors if query fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot fetch late books: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
    }
    return lateBookIds; // Returns collection of late book IDs
}