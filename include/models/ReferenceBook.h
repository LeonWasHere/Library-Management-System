/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: ReferenceBook.h
 * Description: C++ declaration file for the child class ReferenceBook used in the Library Management System.
 * Inherits from the abstract base class Book publicly only (does not inherit from Borrowable).
 * Implements polymorphic methods to identify the book type, attribute, and display details.
 */

// Prevents multiple inclusions of "ReferenceBook.h"
#ifndef REFERENCEBOOK_H
#define REFERENCEBOOK_H

// User-defined Header Files
#include "Book.h"
#include "../enums/ReferenceType.h"

// Child class of Book that represents a ReferenceBook (reference book)
class ReferenceBook : public Book {
	private:
		ReferenceType referenceType; // Stores the attribute of the ReferenceBook

	public:
	// Parameterized Constructor

		// Constructs a ReferenceBook object with the book ID, ISBN, title, author, genre, published date, publisher details, and the attribute of the ReferenceBook
		ReferenceBook(int bookId, const std::string &isbn, const std::string &title, const std::string &author, const std::string &genre, const std::string &publishedDate, const std::string &publisherDetails, ReferenceType referenceType);

	// Overridden Destructor

		// Shows cleanup of derived class during destruction
		~ReferenceBook() override;

    // Encapsulation: Getters

		// Returns the attribute of the ReferenceType
        ReferenceType getReferenceType();

    // Encapsulation: Setters

		// Sets the attribute for the ReferenceBook
        void setReferenceType(ReferenceType referenceType);

	// Overridden Methods (Book)	

		// Returns the type in string format for display
		std::string getType() const override;

		// Returns the attribute in string format for display
		std::string getAttribute() const override;

		// Displays the details of the ReferenceBook object
		void displayDetails() const override;
};

#endif