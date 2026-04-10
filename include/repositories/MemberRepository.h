/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: MemberRepository.h
 * Description: C++ declaration file for the MemberRepository class.
 * Provides methods to wrap database operations for the Member table.
 */

// Prevents multiple inclusions of "MemberRepository.h" 
#ifndef MEMBERREPOSITORY_H
#define MEMBERREPOSITORY_H

// User-defined Header File 
#include "../models/Member.h"
#include "../models/FreeMember.h"
#include "../models/PremiumMember.h"
#include "../operations/DatabaseHandlerOperation.h"

#include <vector> // For storing and returning collections of Member objects

// Class that creates the Member table and manages its entries in the database
class MemberRepository {
    private:
        // Creates the correct subclass based on Member type
        Member *createMemberFromRow(char **argv);

    public:
        // Creates Member table if it does not exist
        void createTable();

        // C - Creates a new Member entry
        bool addMember(const Member& member); /** TODO: Check if I need to explicetly pass the memberType in here */

        // R - Reads all Member entries
        std::vector<Member*> getAllMembers();

        // R - Reads a Member entry by ID
        Member *getMemberById(int id);

        // U - Updates a Member entry by ID
        bool updateMemberById(int id, const Member &member);

        // D - Deletes a Member entry by ID
        bool deleteMemberById(int id);

        /**
         * TODO: Implements a search function that finds books by keyword (name, address, contactInfo)
         */
};

#endif