/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: Book.h
 * Description: C++ declaration file for the abstract base class Book used in the Library Management System.
 * Acts as the model interface for the system, which mirrors attributes of the Book table.
 */

// Prevents multiple inclusions of "Book.h"
#ifndef BOOK_H
#define BOOK_H

#include <iostream>  // For standard input/output utilities
#include <string>    // For standard string utilities

// Abstract base class representing a generic Book
class Book {
	protected:
		int bookId;                    // Stores the unique Book ID for database
		std::string isbn;              // Stores the International Standard Book Number (ISBN) of the Book
		std::string title;             // Stores the title of the Book
		std::string author;            // Stores the author of the Book
		std::string genre;             // Stores the genre of the Book
		std::string publishedDate;     // Stores the published date of the Book
		std::string publisherDetails;  // Stores the publisher details of the Book

	public:
	// Default Constructor

		// Constructs a Book object with the default keyword (explicit)
		Book() = default;
		
	// Parameterized Constructor

		// Constructs a Book object with the book ID, ISBN, title, author, genre, published date, and publisher details
		Book(int bookId, const std::string &isbn, const std::string &title, const std::string &author,
            const std::string &genre, const std::string &publishedDate, const std::string &publisherDetails);

	// Virtual Destructor

		// Enables polymorphic cleanup in derived classes
		virtual ~Book();			

	// Encapsulation: Getters	
		
		// Returns the book ID of the Book
		int getId() const;

		// Returns the ISBN of the Book
		std::string getIsbn() const;

		// Returns the title of the Book 
		std::string getTitle() const;

		// Returns the author of the Book
		std::string getAuthor() const;
		
		// Returns the genre of the Book
        std::string getGenre() const;

		// Returns the published date of the Book
		std::string getPublishedDate() const;

		// Returns the publisher details of the Book
		std::string getPublisherDetails() const;

    // Encapsulation: Setters
		
		// Sets the book ID for the Book
		void setId(int bookID);

		// Sets the ISBN for the Book
        void setIsbn(const std::string &isbn);

		// Sets the title for the Book
        void setTitle(const std::string &title);

		// Sets the author for the Book
        void setAuthor(const std::string &author);

		// Sets the genre for the Book
        void setGenre(const std::string &genre);

		// Sets the published date for the Book
        void setPublishedDate(const std::string &publishedDate);

		// Sets the publisher details for the Book
        void setPublisherDetails(const std::string &publisherDetails);
		
	// Pure Virtual Methods
	// (must be implemented and overridden in the child class)

		// Returns the type of the Book
		virtual std::string getType() const = 0;

		// Returns the attribute of the Book
		virtual std::string getAttribute() const = 0;

		// Displays the details of the Book
		virtual void displayDetails() const = 0;
};

#endif