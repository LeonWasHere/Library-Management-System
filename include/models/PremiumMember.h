/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: PremiumMember.h
 * Description: C++ declaration file for the child class PremiumMember used in the Library Management System.
 * Inherits from the abstract base class Member (which has generic and member-specific pure virtual methods).
 * Implements polymorphic methods to identify the member type and display details.
 */

// Prevents multiple inclusions of "PremiumMember.h"
#ifndef PREMIUMMEMBER_H
#define PREMIUMMEMBER_H

// User-defined Header File  
#include "Member.h"
#include "../interfaces/Borrowable.h"

#include <vector>  // For handling dynamic list of borrowed book IDs
#include <memory>  // For managing smart pointers and ownership safely


// Child class of Member that represents a PremiumMember (premium member)
class PremiumMember : public Member {
	private:
		std::vector<int> borrowedBookIds; // Tracks IDs of borrowed books
	public:
	// Parameterized Constructor

		// Constructs a PremiumMember object with the member ID, name, address, and contact info
		PremiumMember(int memberId, const std::string &name, const std::string &address, const std::string &contactInfo);
		
	// Overridden Destructor

		// Shows cleanup of derived class during destruction
		~PremiumMember() override;

	// Overridden Methods (Member)

		// Returns the type in string format for display
        std::string getType() const override;

		// Returns the string version of the PremiumMember object
		std::string toString() const override;

		// Displays the details of the PremiumMember object
		void displayDetails() const override;

        // Returns boolean to indicate if the Member can borrow books
        bool canBorrow() const override;

		// Calculates and returns the fees of the Member
        double calculateFees(const std::string &dueDate, const std::string &returnDate) const override;

		// Returns boolean to indicate if the Member is upgradeable to PremiumMember
        bool upgradeableToPremium() const override;

		// Returns boolean to indicate if the Member is upgradeable to FreeMember
        bool downgradeableToFree() const override;

	// PremiumMember-Specific Methods	

        // Adds book ID from borrowed list (borrowing event)
        void addBorrowedBook(int bookId);

		// Removes book ID from borrowed list (returning event)
        void returnBorrowedBook(int bookId);

		// Returns all borrowed book IDs
        const std::vector<int> &getBorrowedBooks() const;

		/** TODO: Implement a loop logic that also includes the borrowed books in the toString() method */
};

#endif