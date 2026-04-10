/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: EBookFormat.h
 * Description: C++ declaration file for defining the EBookFormat enumeration used to categorize
 * different attribute types for the EBook class in the Library Management System.
 */

// Prevents multiple inclusions of "EBookFormat.h"
#ifndef EBOOKFORMAT_H
#define EBOOKFORMAT_H

// Represents the enum class for EBook format
enum class EBookFormat {
	PDF,
	EPUB,
	MOBI
};

#endif