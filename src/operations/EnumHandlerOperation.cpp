/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: EnumHandlerOperation.cpp
 * Description: C++ implementation file for the EnumHandlerOperation class.
 * Provides mapping methods to convert string values into their corresponding enums.
 */

// User-defined Header File  
#include "../../include/operations/EnumHandlerOperation.h"

// Maps string to EBookFormat enum
EBookFormat EnumHandlerOperation::mapToEBookFormat(const std::string &eBookFormat) {
    // Matches against possible formats
    if (eBookFormat == "EPUB") {
        return EBookFormat::EPUB;
    }
    if (eBookFormat == "MOBI") {
        return EBookFormat::MOBI;
    }
    // Defaults to PDF if no match found
    return EBookFormat::PDF;
}

// Maps string to ReferenceType enum
ReferenceType EnumHandlerOperation::mapToReferenceType(const std::string &referenceType) {
    // Matches against possible reference types
    if (referenceType == "SCIENTIFIC") {
        return ReferenceType::SCIENTIFIC;
    }
    if (referenceType == "GEOGRAPHIC") {
        return ReferenceType::GEOGRAPHIC;
    }
    if (referenceType == "DICTIONARY") {
        return ReferenceType::DICTIONARY;
    }
    // Defaults to HISTORICAL if no match found
    return ReferenceType::HISTORICAL;
}

// Maps string to CoverType enum
CoverType EnumHandlerOperation::mapToCoverType(const std::string &coverType) {
    // Matches against possible cover types
    if (coverType == "PAPERBACK") {
        return CoverType::PAPERBACK;
    }
    // Defaults to HARD_COVER if no match found
    return CoverType::HARD_COVER;
}