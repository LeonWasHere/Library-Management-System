/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: ReferenceType.h
 * Description: C++ declaration file for defining the ReferenceType enumeration used to categorize
 * different attribute types for the ReferenceBook class in the Library Management System.
 */

// Prevents multiple inclusions of "ReferenceType.h" 
#ifndef REFERENCETYPE_H
#define REFERENCETYPE_H

// Represents the enum for ReferenceBook reference type
enum class ReferenceType {
	HISTORICAL,
	SCIENTIFIC,
	GEOGRAPHIC,
	DICTIONARY
};

#endif