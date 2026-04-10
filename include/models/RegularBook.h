/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: RegularBook.h
 * Description: C++ declaration file for the child class RegularBook used in the Library Management System.
 * Inherits from the abstract base class Book and the abstract (interface) class Borrowable publicly.
 * Implements polymorphic methods to identify the book type, attribute, and display details.
 */

// Prevents multiple inclusion of "RegularBook.h"
#ifndef REGULARBOOK_H
#define REGULARBOOK_H

// User-defined Header Files
#include "Book.h"
#include "../interfaces/Borrowable.h"
#include "../enums/CoverType.h"

// Child class of Book that represents an RegularBook (regular book)
class RegularBook : public Book, public Borrowable {
	private:
		CoverType coverType; // Stores the attribute of the RegularBook

	public:
	// Parameterized Constructor

		// Constructs an RegularBook object with the book ID, ISBN, title, author, genre, published date, publisher details, and the attribute of the RegularBook
		RegularBook(int bookId, const std::string &isbn, const std::string &title, const std::string &author, const std::string &genre, const std::string &publishedDate, const std::string &publisherDetails, CoverType CoverType);

	// Overridden Destructor

		// Shows cleanup of derived class during destruction
		~RegularBook() override;

    // Encapsulation: Getters

		// Returns the attribute of the RegularBook
        CoverType getCoverType();

    // Encapsulation: Setters

		// Sets the attribute for the RegularBook
        void setCoverType(CoverType coverType);

	// Overridden Methods (Book)

		// Returns the type in string format for display
		std::string getType() const override;

		// Returns the attribute in string format for display
		std::string getAttribute() const override;

		// Displays the details of the RegularBook object
		void displayDetails() const override;

	// Overridden Methods (Borrowable)	

		// Returns the maximum borrow days allowed (default: 14 days)
		int maxBorrowDays() const override;

		// Returns boolean to indicate if it is borrowable by a FreeMember (default: false)
		bool borrowableByFree() const override;

		// Returns boolean to indicate if it is borrowable by PremiumMember (default: true)
		bool borrowableByPremium() const override;

		// Records and returns the time when the book was borrowed
		std::chrono::system_clock::time_point borrowBook() override;

		// Records and returns the time when the book was returned
		std::chrono::system_clock::time_point returnBook() override;
};

#endif