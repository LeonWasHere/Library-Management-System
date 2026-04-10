/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: EnumHandlerOperation.h
 * Description: C++ declaration file for the EnumHandlerOperation class.
 * Provides mapping methods to convert string values into their corresponding enums.
 */

// Prevents multiple inclusions of "EnumHandlerOperation.h" 
#ifndef ENUMHANDLEROPERATION_H
#define ENUMHANDLEROPERATION_H

// User-defined Header File  
#include "../enums/EBookFormat.h"
#include "../enums/ReferenceType.h"
#include "../enums/CoverType.h"

#include <iostream> // For standard input/output utilities

// Class that maps string values to enums
class EnumHandlerOperation {
    public:
        // Maps string value to EBookFormat enum
        EBookFormat mapToEBookFormat(const std::string &eBookformat);

        // Maps string value to ReferenceType enum
        ReferenceType mapToReferenceType(const std::string &referenceType);

        // Maps string value to CoverType enum
        CoverType mapToCoverType(const std::string &coverType);
};

#endif