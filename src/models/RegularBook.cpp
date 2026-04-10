/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: RegularBook.cpp
 * Description: C++ implementation file for the child class RegularBook used in the Library Management System.
 * Inherits from the abstract base class Book and the abstract (interface) class Borrowable publicly.
 * Implements polymorphic methods to identify the book type, attribute, and display details.
 */

// User-defined Header File  
#include "../../include/models/RegularBook.h"

/**
 * Parameterized Constructor:
 * --------------------------
 * Constructs a RegularBook object with the book ID, ISBN, title, author, genre, published date, publisher details, and the attribute of the RegularBook.
 * Uses initializer list to initialize attributes.
 */
RegularBook::RegularBook(int bookId, const std::string &isbn, const std::string &title, const std::string &author, const std::string &genre, const std::string &publishedDate, const std::string &publisherDetails, CoverType CoverType)
	: Book(bookId, isbn, title, author, genre, publishedDate, publisherDetails), coverType(coverType) {}

/**
 * Destructor:
 * -----------
 * Destructs a RegularBook object when it goes out of scope.
 * Shows cleanup of derived class during destruction.
 * Debug message commented out for developer use.
 */
RegularBook::~RegularBook() {
	// std::cout << "RegularBook object deleted." << std::endl;
}

// Encapsulation: Getters

// Returns the attribute of the RegularBook
CoverType RegularBook::getCoverType() {
	return coverType;
}

// Encapsulation: Setters

// Sets the attribute for the RegularBook
void RegularBook::setCoverType(CoverType coverType) {
	this->coverType = coverType;
}

// Overridden Methods (Book)

// Returns the type in string format for display
std::string RegularBook::getType() const {
	return "RegularBook";
}

// Returns the attribute in string format for display
std::string RegularBook::getAttribute() const {
	switch (coverType) {
		case CoverType::PAPERBACK:
			return "PAPERBACK";
		default:
			return "HARD_COVER";	
	}
}

// Displays the details of the RegularBook object
void RegularBook::displayDetails() const {
	std::cout << "[Regular Book]\nID: " << getId() <<
	"\nTitle: " << getTitle() <<
	"\nAuthor: " << getAuthor() <<
	"\nISBN: " << getIsbn() <<
	"\nGenre: " << getGenre() <<
	"\nPublished Date: " << getPublishedDate() <<
	"\nPublisher Details: " << getPublisherDetails() <<
	"\nCover Type: " << getAttribute() << std::endl;
}

// Overridden Methods (Borrowable)

// Returns the maximum borrow days allowed (default: 14 days)
int RegularBook::maxBorrowDays() const {
	return 14;
}

// Returns boolean to indicate if it is borrowable by a FreeMember (default: false)
bool RegularBook::borrowableByFree() const {
	return false;
}

// Returns boolean to indicate if it is bottowable by PremiumMember (default: true)
bool RegularBook::borrowableByPremium() const {
    return true;
}

// Records and returns the time when the book was borrowed
std::chrono::system_clock::time_point RegularBook::borrowBook() {
	std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
	return currentTime;
}

// Records and returns the time when the book was returned
std::chrono::system_clock::time_point RegularBook::returnBook() {
	std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
	return currentTime;
}