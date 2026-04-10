/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: MemberRepository.cpp
 * Description: C++ implementation file for the MemberRepository class.
 * Provides methods to wrap database operations for the Member table.
 */

// User-defined Header File 
#include "../../include/repositories/MemberRepository.h"

// Defines schema for the Member table
void MemberRepository::createTable() {
    const char *createTableSQL =
        "CREATE TABLE IF NOT EXISTS Member ("
        "memberId INTEGER PRIMARY KEY AUTOINCREMENT, "
        "name TEXT NOT NULL, "
        "address TEXT, "
        "contactInfo TEXT, "
        "memberType TEXT NOT NULL);";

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
        std::cerr << "ERROR: Cannot create Member table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
    }
}

// Adds a new Member entry
bool MemberRepository::addMember(const Member &member) {

    // Builds SQL insert statement using Member object values
    std::string insertSQL = 
        "INSERT INTO Member(name, address, contactInfo, memberType) VALUES ('" +
        member.getName() + "', '" + member.getAddress() + "', '" +
        member.getContactInfo() + "', '" + member.getType() + "');";

    // Checks if the SQL statement was executed successfully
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
        std::cerr << "ERROR: Cannot insert to Member table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return false;
    }
    return true; // Returns true if insertion succeeded
}

// Creates the correct subclass based on member type
Member *MemberRepository::createMemberFromRow(char **argv) {
    // argv[0] = memberId, argv[1] = name, argv[2] = address, 
    // argv[3] = contactInfo, argv[4] = memberType

    // Converts columns into usable types
    int id = argv[0] ? std::stoi(argv[0]) : 0;
    std::string memberType = argv[4] ? argv[4] : "";

    // Handles FreeMember type
    if (memberType == "FreeMember") {
        // Builds and returns FreeMember object
        return new FreeMember(id, argv[1], argv[2], argv[3]);

    // Handles PremiumMember type    
    } else if (memberType == "PremiumMember") {
        // Builds and returns PremiumMember object
        return new PremiumMember(id, argv[1], argv[2], argv[3]);
    }

    // Handles unknown type
    std::cerr << "ERROR: Unknown Member Type: '" + memberType + "'" << std::endl;
    return nullptr;
}

// Retrieves all members
std::vector<Member*> MemberRepository::getAllMembers() {
    std::vector<Member*> members;
    std::string selectSQL = "SELECT * FROM Member;";

    // Defines callback to build Member objects from rows
    auto callback = [](void *data, int argc, char **argv, char **colNames) -> int {
        auto *members = static_cast<std::vector<Member*>*>(data);
        MemberRepository repository;
        Member *member = repository.createMemberFromRow(argv);
        if (member) {
            members->push_back(member); // Adds member to collection
        }
        return 0; // Continues iteration
    };

    // Checks if the SQL statement was executed successfully
    char *errorMessage = nullptr;
    int result = sqlite3_exec(
        DatabaseHandlerOperation::getInstance().getDBHandler(),  // Uses singleton DB handler
        selectSQL.c_str(),                                       // SQL command
        callback,                                                // Callback to process rows
        &members,                                                // Passes vector as callback data
        &errorMessage                                            // Captures error message
    );

    // Handles erros if query fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot select from Member table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
    }
    return members; // Returns collection of members
}

// Retrieves one member by ID
Member *MemberRepository::getMemberById(int id) {
    sqlite3 *dbHandler = DatabaseHandlerOperation::getInstance().getDBHandler();
    std::string selectSQL = "SELECT * FROM Member WHERE memberId=" + std::to_string(id) + ";";

    Member *member = nullptr;
    char *errorMessage = nullptr;

    // Defines callback to build Member object from row
    auto callback = [](void *data, int argc, char **argv, char **colNames) -> int {
        Member **ptrMember = static_cast<Member**>(data);
        MemberRepository repository;
        *ptrMember = repository.createMemberFromRow(argv); // Assigns created member
        return 0;
    };

    int result = sqlite3_exec(
        dbHandler,          // Uses singleton DB handler
        selectSQL.c_str(),  // SQL command
        callback,           // Callback to process row
        &member,            // Passes pointer as callback data
        &errorMessage       // Captures error message
    );

    // Handles errors if query fails
    if (result != SQLITE_OK) {
        std::cerr << "ERROR: Cannot fetch entry from Member table: " << errorMessage << std::endl;
        sqlite3_free(errorMessage);
        return nullptr; // Returns nullptr if not found
    }

    return member; // Returns found member
}

// Updates one member by ID
bool MemberRepository::updateMemberById(int id, const Member &member) {
    sqlite3 *dbHandler = DatabaseHandlerOperation::getInstance().getDBHandler();

    // Builds SQL update statement
    std::string updateSQL =
        "UPDATE Member SET "
        "name='" + member.getName() + "', "
        "address='" + member.getAddress() + "', "
        "contactInfo='" + member.getContactInfo() + "', "
        "memberType='" + member.getType() + "' "
        "WHERE memberId=" + std::to_string(id) + ";";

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
        std::cerr << "ERROR: Cannot update member: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return false;
    }

     // Checks if any row was actually updated
    if (sqlite3_changes(dbHandler) == 0) {
        return false;
    }
    return true; // Returns true if update succeeded
}

// Deletes one member by ID
bool MemberRepository::deleteMemberById(int id) {
    sqlite3 *dbHandler = DatabaseHandlerOperation::getInstance().getDBHandler();
    std::string deleteSQL = "DELETE FROM Member WHERE memberId=" + std::to_string(id) + ";";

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
        std::cerr << "ERROR: Cannot delete member: " << errorMessage << std::endl;
        sqlite3_free(errorMessage); // Frees error message
        return false;
    }

    // Checks if any row was deleted
    if (sqlite3_changes(dbHandler) == 0) {
        return false;
    }

    return true; // Returns true if deletion succeeded
}