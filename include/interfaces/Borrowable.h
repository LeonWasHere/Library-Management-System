/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: Borrowable.h
 * Description: C++ declaration file for the Borrowable abstract class (interface-like).
 * Provides methods through a contract for Book types that can be borrowed (e.g., EBook, RegularBook).
 */

// Prevents multiple inclusions of "Borrowable.h" 
#ifndef BORROWABLE_H
#define BORROWABLE_H

#include <chrono> // For modern time operations (e.g., system_clock, time_point)

// Abstract class representing an interface for Borrowable Books
class Borrowable {
	public:
	// Virtual destructor

		// Enables polymorphic cleanup in derived classes
		virtual ~Borrowable() = default;

	// Pure Virtual Methods	

		// Returns the maximum borrow days allowed (default: 14 days)
		virtual int maxBorrowDays() const = 0;

		// Returns boolean to indicate if it is borrowable by a FreeMember (default: false)
		virtual bool borrowableByFree() const = 0;

		// Returns boolean to indicate if it is bottowable by PremiumMember (default: true)
		virtual bool borrowableByPremium() const = 0;

        // Records and returns the time when the book was borrowed
		virtual std::chrono::system_clock::time_point borrowBook() = 0;

		// Records and returns the time when the book was returned
		virtual std::chrono::system_clock::time_point returnBook() = 0;
};

#endif