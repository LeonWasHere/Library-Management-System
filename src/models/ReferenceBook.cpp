/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: EBook.cpp
 * Description: C++ implementation file for the child class ReferenceBook used in the Library Management System.
 * Inherits from the abstract base class Book publicly only (does not inherit from Borrowable).
 * Implements polymorphic methods to identify the book type, attribute, and display details.
 */

// User-defined Header File  
#include "../../include/models/ReferenceBook.h"

/**
 * Parameterized Constructor:
 * --------------------------
 * Constructs an ReferenceBook object with the book ID, ISBN, title, author, genre, published date, publisher details, and the attribute of the ReferenceBook.
 * Uses initializer list to initialize attributes.
 */
ReferenceBook::ReferenceBook(int bookId, const std::string &isbn, const std::string &title, const std::string &author, const std::string &genre, const std::string &publishedDate, const std::string &publisherDetails, ReferenceType referenceType)
	: Book(bookId, isbn, title, author, genre, publishedDate, publisherDetails), referenceType(referenceType) {}

/**
 * Destructor:
 * -----------
 * Destructs an ReferenceBook object when it goes out of scope.
 * Shows cleanup of derived class during destruction.
 * Debug message commented out for developer use.
 */
ReferenceBook::~ReferenceBook() {
	// std::cout << "ReferenceBook object deleted." << std::endl;
}

// Encapsulation: Getters

// Returns the attribute of the ReferenceBook
ReferenceType ReferenceBook::getReferenceType() {
    return referenceType;
};

// Encapsulation: Setters

// Sets the attribute for the ReferenceType
void ReferenceBook::setReferenceType(ReferenceType referenceType) {
    this->referenceType = referenceType;
};

// Overridden Methods (Book)

// Returns the type in string format for display
std::string ReferenceBook::getType() const {
	return "ReferenceBook";
}

// Returns the attribute in string format for display
std::string ReferenceBook::getAttribute() const {
	switch (referenceType) {
		case ReferenceType::SCIENTIFIC:
			return "SCIENTIFIC";
		case ReferenceType::GEOGRAPHIC:
			return "GEOGRAPHIC";
		case ReferenceType::DICTIONARY:
			return "DICTIONARY";
		default:
			return "HISTORICAL";			
	}
}

// Displays the details of the ReferenceBook object
void ReferenceBook::displayDetails() const {
	std::cout << "[Reference Book]\nID: " << getId() <<
	"\nTitle: " << getTitle() <<
	"\nAuthor: " << getAuthor() <<
	"\nISBN: " << getIsbn() <<
	"\nGenre: " << getGenre() <<
	"\nPublished Date: " << getPublishedDate() <<
	"\nPublisher Details: " << getPublisherDetails() <<
	"\nReference Type: " << getAttribute() << std::endl;
}