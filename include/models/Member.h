/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: Member.h
 * Description: C++ declaration file for the abstract base class Member used in the Library Management System.
 * Acts as the model interface for the system, which mirrors attributes of the Member table.
 */

// Prevents multiple inclusions of "Member.h"
#ifndef MEMBER_H
#define MEMBER_H

#include <iostream>  // For standard input/output utilities
#include <string>    // For standard string utilities

// Abstract base class representing a generic Member
class Member {
	protected:
		int memberId;            // Stores unique Member ID for database
		std::string name;        // Stores the name of the Member
		std::string address;     // Stores the address of the Member
		std::string contactInfo; // Stores the contact info (email) of the Member
	public:
	// Default Constructor

		// Constructs a Member object with the default keyword (explicit)
		Member() = default;

	// Parameterized Constructor	

		// Constructs a Member object with the member ID, name, address, and contact info
		Member(int memberId, const std::string &name, const std::string &address, const std::string &contactInfo);

	// Virtual Destructor

		// Enables polymorphic cleanup in derived classes
		virtual ~Member();

	// Encapsulation: Getters	
		
		// Returns the member ID of the Member
		int getId() const;

		// Returns the name of the Member
		std::string getName() const;

		// Returns the address of the Member
		std::string getAddress() const;

		// Returns the contact info of the Member
		std::string getContactInfo() const;

	// Encapsulation: Setters	
		
		// Sets the member ID for the Member
        void setId(int memberId);

		// Sets the name for the Member
		void setName(const std::string &name);

		// Sets the address for the Member
		void setAddress(const std::string &address);

		// Sets the contact info for the Member
		void setContactInfo(const std::string &contactInfo);

	// Pure Virtual Methods
	// (must be implemented and overridden in the child class)	

		// Returns the type in string format for display
		virtual std::string getType() const = 0;

		// Returns the string version of the Member object
		virtual std::string toString() const = 0;

		// Displays the details of the Member
		virtual void displayDetails() const = 0;

		// Returns boolean to indicate if the Member can borrow books
		virtual bool canBorrow() const = 0;

		// Calculates and returns the fees of the Member
		virtual double calculateFees(const std::string &dueDate, const std::string &returnDate) const = 0;

		// Returns boolean to indicate if the Member is upgradeable to PremiumMember
		virtual bool upgradeableToPremium() const = 0;

		// Returns boolean to indicate if the Member is upgradeable to FreeMember
		virtual bool downgradeableToFree() const = 0;
};

#endif