/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: EBook.cpp
 * Description: C++ implementation file for the child class EBook used in the Library Management System.
 * Inherits from the abstract base class Book and the abstract (interface) class Borrowable publicly.
 * Implements polymorphic methods to identify the book type, attribute, and display details.
 */

// User-defined Header File 
#include "../../include/models/EBook.h"

/**
 * Parameterized Constructor:
 * --------------------------
 * Constructs an EBook object with the book ID, ISBN, title, author, genre, published date, publisher details, and the attribute of the EBook.
 * Uses initializer list to initialize attributes.
 */
EBook::EBook(int bookId, const std::string &isbn, const std::string &title, const std::string &author, const std::string &genre, const std::string &publishedDate, const std::string &publisherDetails, EBookFormat eBookFormat)
	: Book(bookId, isbn, title, author, genre, publishedDate, publisherDetails), eBookFormat(eBookFormat) {}
		
/**
 * Destructor:
 * -----------
 * Destructs an EBook object when it goes out of scope.
 * Shows cleanup of derived class during destruction.
 * Debug message commented out for developer use.
 */
EBook::~EBook() {
	// std::cout << "EBook object deleted." << std::endl;
}	

// Encapsulation: Getters

// Returns the attribute of the EBook
EBookFormat EBook::getEBookFormat() {
    return eBookFormat;
}

// Encapsulation: Setters

// Sets the attribute for the EBook
void EBook::setEBookFormat(EBookFormat eBookFormat) {
    this->eBookFormat = eBookFormat;
};

// Overridden Methods (Book)

// Returns the type in string format for display
std::string EBook::getType() const {
	return "EBook";
}

// Returns the attribute in string format for display
std::string EBook::getAttribute() const {
	switch (eBookFormat) {
		case EBookFormat::EPUB:
			return "EPUB";
		case EBookFormat::MOBI:
			return "MOBI";	
		default:
			return "PDF";		
	}
}

// Displays the details of the EBook object
void EBook::displayDetails() const {
	std::cout << "[E-Book]\nID: " << getId() <<
	"\nTitle: " << getTitle() <<
	"\nAuthor: " << getAuthor() <<
	"\nISBN: " << getIsbn() <<
	"\nGenre: " << getGenre() <<
	"\nPublished Date: " << getPublishedDate() <<
	"\nPublisher Details: " << getPublisherDetails() <<
	"\nE-Book Format: " << getAttribute() << std::endl;
}

// Overridden Methods (Borrowable)

// Returns the maximum borrow days allowed (default: 14 days)
int EBook::maxBorrowDays() const {
	return 14;
}

// Returns boolean to indicate if it is borrowable by a FreeMember (default: false)
bool EBook::borrowableByFree() const {
	return false;
}

// Returns boolean to indicate if it is bottowable by PremiumMember (default: true)
bool EBook::borrowableByPremium() const {
	return true;
}

// Records and returns the time when the book was borrowed
std::chrono::system_clock::time_point EBook::borrowBook() {
	std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
	return currentTime;
}

// Records and returns the time when the book was returned
std::chrono::system_clock::time_point EBook::returnBook() {
	std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
	return currentTime;
}