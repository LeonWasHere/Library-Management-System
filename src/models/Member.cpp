/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: Member.cpp
 * Description: C++ implementation file for the Member class used in the Library Management System.
 * Provides common attributes and polymorphic methods for FreeMember, and PremiumMember.
 * Includes encapsulated accessors and virtual methods for displaying and identifying member types.
 */

// User-defined Header File 
#include "../../include/models/Member.h"

/**
 * Parameterized Constructor:
 * --------------------------
 * Constructs a Member object with the member ID, name, address, and contact info.
 * Uses initializer list to initialize attributes.
 */
Member::Member(int memberId, const std::string &name, const std::string &address, const std::string &contactInfo) 
	: memberId(memberId), name(name), address(address), contactInfo(contactInfo) {}

// Virtual Destructor

/**
 * Destructor:
 * -----------
 * Destructs a Member object when it goes out of scope.
 * Enables polymorphic cleanup in derived classes.
 * Debug message commented out for developer use.
 */
Member::~Member() {
	// std::cout << "Member object was deleted." << std::endl;
}	
		
// Encapsulation: Getters

// Returns the member ID of the Member
int Member::getId() const {
	return memberId;
}

// Returns the name of the Member
std::string Member::getName() const {
	return name;
}

// Returns the address of the Member
std::string Member::getAddress() const {
	return address;
}

// Returns the contact info of the Member
std::string Member::getContactInfo() const {
	return contactInfo;
}

// Encapsulation: Setters	
		
// Sets the member ID for the Member
void Member::setId(int memberId) {
    this->memberId = memberId;
}

// Sets the name for the Member
void Member::setName(const std::string &name) {
	this->name = name;
}

// Sets the address for the Member
void Member::setAddress(const std::string &address) {
	this->address = address;
}

// Sets the contact info for the Member
void Member::setContactInfo(const std::string &contactInfo) {
	this->contactInfo = contactInfo;
}