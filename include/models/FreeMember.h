/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: FreeMember.h
 * Description: C++ declaration file for the child class FreeMember used in the Library Management System.
 * Inherits from the abstract base class Member (which has generic and member-specific pure virtual methods).
 * Implements polymorphic methods to identify the member type and display details.
 */


// Prevents multiple inclusions of "FreeMember.h"
#ifndef FREEMEMBER_H
#define FREEMEMBER_H

// User-defined Header File  
#include "Member.h"

// Child class of Member that represents a FreeMember (free member)
class FreeMember : public Member {
	public:
	// Parameterized Constructor

		// Constructs a FreeMember object with the member ID, name, address, and contact info
		FreeMember(int memberId, const std::string &name, const std::string &address, const std::string &contactInfo);
		
	// Overridden Destructor

		// Shows cleanup of derived class during destruction
		~FreeMember() override;

	// Overridden Methods (Member)	

		// Returns the type in string format for display
        std::string getType() const override;

		// Returns the string version of the FreeMember object
		std::string toString() const override;

		// Displays the details of the FreeMember object
		void displayDetails() const override;

        // Returns boolean to indicate if the Member can borrow books
        bool canBorrow() const override;

		// Calculates and returns the fees of the Member
        double calculateFees(const std::string &dueDate, const std::string &returnDate) const override;

		// Returns boolean to indicate if the Member is upgradeable to PremiumMember
        bool upgradeableToPremium() const override;

		// Returns boolean to indicate if the Member is upgradeable to FreeMember
        bool downgradeableToFree() const override;
};

#endif