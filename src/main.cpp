/**
 * Author: Leon Wasiliew
 * Student W#: W0496661
 * Class: PROG2100 - Programming C++
 * Start Date: 2025-12-03
 * Last Update: 2025-12-07
 * File Name: main.cpp
 * Description: C++ program that implements the Library Management System.
 * Supports the management and persistence of Members, Books, and Transactions.
 * It is the final project of the PROG2100 - Programming C++ that demonstrates
 * what I have learned up to this point in C++.
 */

 // User-defined Header File 
#include "../include/operations/DatabaseHandlerOperation.h"
#include "../include/operations/DateHandlerOperation.h"
#include "../include/operations/EnumHandlerOperation.h"
#include "../include/operations/InputHandlerOperation.h"
#include "../include/repositories/AdministratorRepository.h"
#include "../include/repositories/BookRepository.h"
#include "../include/repositories/MemberRepository.h"
#include "../include/repositories/TransactionRepository.h"


/**
 * Utility function to display the user manual.
 * Prints program overview and available menu options.
 */
void displayUserManual() {
	std::cout << "# Library Management System - User Manual\n" << std::endl;

	// Introduction
	std::cout << "This program allows administrators to manage library members, books, and transactions.\n"
			  << "It demonstrates core concepts of C++ including OOP, database integration with SQLite,\n"
			  << "and menu-driven user interaction.\n" << std::endl;

	// Login Instructions
	std::cout << "## Login\n"
			  << "- You must log in with a valid administrator username and password.\n"
			  << "- If login fails, you will be prompted again.\n"
			  << "- After three failed attempts, you will be instructed to inform your IT Admin.\n"
			  << "- After five failed attempts, the program will end and the IT Admin will be informed.\n" << std::endl;

	// Main Menu Overview
	std::cout << "## Main Menu Options\n"
			  << "1. Member Management\n"
			  << "- Add New Member.\n"
			  << "- Display All Members.\n"
			  << "- Search Member By ID.\n"
			  << "- Modify Member By ID.\n"
			  << "- Delete Member By ID.\n"
			  << "- Return to Main Menu.\n"
			  << "2. Book Management\n"
			  << "- Add New Book.\n"
			  << "- Display All Books.\n"
			  << "- Search Book By ID.\n"
			  << "- Modify Book By ID.\n"
			  << "- Delete Book By ID.\n"
			  << "- Return to Main Menu.\n"
			  << "3. Transaction Management\n"
			  << "- Record New Borrow Transaction.\n"
			  << "- Display All Transactions.\n"
			  << "- Search Transaction By ID.\n"
			  << "- Mark Transaction as Returned.\n"
			  << "- View Member Fees & Late Books.\n"
			  << "- Return to Main Menu.\n"
			  << "4. Display User Manual\n"
			  << "- Shows this guide.\n"
			  << "0. Exit Program\n"
			  << "- Terminates the application.\n" << std::endl;
	
	// Notes
	std::cout << "## Notes\n"
			  << "- Input is validated using InputHandlerOperation.\n"
			  << "- Enumerations (e.g., book types, member types) are handled by EnumHandlerOperation.\n"
			  << "- Dates are managed by DateHandlerOperation for borrow/return calculations.\n"
			  << "- All data is persisted in SQLite tables created by repository classes.\n" << std::endl;
			  
	std::cout<< "End of User Manual.\n" << std::endl;
}


/**
 * Program Entry (main)
 * --------------------
 * Launches the Library Management System.
 * Initializes repositories, authenticates administrator, and runs main menu loop.
 */
int main() {
    AdministratorRepository adminRepo;  // Creates an instance of the AdministratorRepository
    adminRepo.createTable();            // Ensures Administrator table exists

	BookRepository bookRepo;  // Creates an instance of the BookRepository
	bookRepo.createTable();   // Ensures Book table exists

	MemberRepository memberRepo;  // Creates an instance of the MemberRepository
	memberRepo.createTable();     // Ensures Member table exists

	TransactionRepository transactionRepo;  // Creates an instance of the TransactionRepository
	transactionRepo.createTable();          // Ensures Transaction table exists

	InputHandlerOperation inputOps; // Creates an instance of the InputHandlerOperation

	EnumHandlerOperation enumOps; // Creates an instance of the EnumHandlerOperation

	std::string username;  // Stores the user input for the username
	std::string password;  // Stores the user input for the password

	int loginAttempts = 0;  // Stores the login attempts
	bool loginLoop = true;  // Controls the login loop

	// Displays the name of the program
	std::cout << "\n--- Library Management System ---\n" << std::endl;

	while (loginLoop) {
		// Prompts for username using InputHandlerOperation method
		username = inputOps.getRequiredInput("Please provide your login", "WARNING: Invalid Input!");

		// Prompts for password using InputHandlerOperation method
		password = inputOps.getRequiredInput("Please enter you password", "WARNING: Invalid Input!");

		// Authenticates administrator credentials
		if (!adminRepo.authenticateAdministrator(username, password)) {

			std::cout << "WARNING: Invalid Input!..." << std::endl;
			loginAttempts++; // Increments login attempts if authentication fails

		} else {

			bool mainMenuLoop = true;  // Controls the main menu loop
			char mainMenuOption;       // Stores the user input for the main menu option

			std::cout << "SUCCESS: Valid Input! Welcome to the Library Management System" << std::endl;

			while (mainMenuLoop) {
				// Displays the main menu options
				std::cout << "\nMain Menu:" << std::endl;
				std::cout << "1. Member Management" << std::endl;
				std::cout << "2. Book Management" << std::endl;
				std::cout << "3. Transaction Management" << std::endl;
				std::cout << "4. Display User Manual" << std::endl;
				std::cout << "0. Exit Program" << std::endl;
				
				// Prompts the user for a menu option
				std::cout << "\nEnter your choice (0-4): ";
				std::cin >> mainMenuOption;
				
				std::cin.clear();             // Clears any error flag
				std::cin.ignore(1000, '\n');  // Discards up to 1000 characrers or until newline

				switch(mainMenuOption) {
					/**
					 * Main Menu [Case '1']
					 * Displays member management options.
					 */
					case '1': {
						// Member Management Menu
						bool memberMenuLoop = true;  // Controls the member menu loop
						char memberMenuOption;       // Stores the user input for the member menu option

						while (memberMenuLoop) {
							// Displays the member menu options
							std::cout << "\nMember Menu:" << std::endl;
							std::cout << "1. Add New Member" << std::endl;
							std::cout << "2. Display All Members" << std::endl;
							std::cout << "3. Search Member By ID" << std::endl;
							std::cout << "4. Modify Member By ID" << std::endl;
							std::cout << "5. Delete Member By ID" << std::endl;
							std::cout << "0. Return to Main Menu" << std::endl;

							// Prompts the user for a menu option
							std::cout << "\nEnter your choice (0-5): ";
							std::cin >> memberMenuOption;

							std::cin.clear();             // Clears any error flag
							std::cin.ignore(1000, '\n');  // Discards up to 1000 characters or until newline

							switch(memberMenuOption) {
								/**
								 * Member Menu [Case '1']
								 * Prompts the user to create a new Member entry.
								 */
								case '1': {
									// Prompts for generic member details using InputHandlerOperation method
									std::string name = inputOps.getRequiredInput("Please provide the Name of the Member", "ERROR: Invalid Input!");
									std::string address = inputOps.getRequiredInput("Please provide the Address of the Member", "ERROR: Invalid Input!");
									std::string contactInfo = inputOps.getValidatedEmail("Please provide the Email Address of the Member", "ERROR: Invalid Input!\nMust contain '@' and '.' to be a valid email.");

									// Prompts for member type using InputHandlerOperation method
									std::string memberType = inputOps.getSelection("Select Member Type", {"FreeMember", "PremiumMember"}, "ERROR: Invalid Input!");

									// Initializes child class based on member type
									if (memberType == "FreeMember") {
										FreeMember freeMember(0, name, address, contactInfo);
										std::string confirmation = inputOps.getSelection("Confirm Adding FreeMember to Database", {"yes", "no"}, "ERROR: Invalid Input!");
										if (confirmation == "yes") {
											memberRepo.addMember(freeMember); // Adds the FreeMember to the Member table
										}
									} else if (memberType == "PremiumMember") {
										PremiumMember premiumMember(0, name, address, contactInfo);
										std::string confirmation = inputOps.getSelection("Confirm Adding PremiumMember to Database", {"yes", "no"}, "ERROR: Invalid Input!");
										if (confirmation == "yes") {
											memberRepo.addMember(premiumMember); // Adds the PremiumMember to the Member table
										}
									}
									break;
								}
								/**
								 * Book Menu [Case '2']
								 * Displays all members from the database.
								 */
								case '2': {
									// Initializes vector to retrieve members to display
									std::vector<Member*> members = memberRepo.getAllMembers();

									// Checks if the vector is empty 
									if (members.empty()) {
										std::cout << "INFO: No Members found in the Database!" << std::endl;
									} else {
										std::cout << "\n--- All Members ---" << std::endl;
										for (Member *member : members) {
											member->displayDetails();
											std::cout << "\n-----------------" << std::endl;
											delete member; // Frees memory
										}
									}
									break;
								}
								/**
								 * Member Menu [Case '3']
								 * Searches for a Member entry by ID.
								 */
								case '3': {
									// Prompts for member ID using InputHandlerOperation method
									int id = inputOps.getValidatedInt("Enter Member ID to Search", "ERROR: Invalid Input!");
									Member *member = memberRepo.getMemberById(id);

									// Checks if a member exists
									if (member) {
										member->displayDetails();
										std::cout << "\n-----------------" << std::endl;
										delete member; // Frees memory
									} else {
										std::cout << "INFO: No Member found with ID " << id << "!" << std::endl;
									}
									break;
								}
								/**
								 * Member Menu [Case '4']
								 * Modifies an existing Member entry by ID.
								 */
								case '4': {
									// Prompts for member ID using InputHandlerOperation method
									int id = inputOps.getValidatedInt("Enter Member ID to Update", "ERROR: Invalid Input!");
									Member *existing = memberRepo.getMemberById(id);

									// Checks if member does not exist
									if (!existing) {
										std::cout << "INFO: No Member found with ID " << id << "!" << std::endl;
										break;
									}

									// Shows current details before prompts
									existing->displayDetails();

									// Preserves current values to avoid empty defaults
									std::string nName = existing->getName();
									std::string nAddress = existing->getAddress();
									std::string nContactInfo = existing->getContactInfo();
									std::string nMemberType = existing->getType();

									delete existing; // Frees memory

									// Prompts for updated member details using InputHandlerOperation method
									if (inputOps.getSelection("Do you want to update the Name", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
										nName = inputOps.getRequiredInput("Please provide the New Name", "ERROR: Invalid Input!");
									}
									if (inputOps.getSelection("Do you want to update the Address", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
										nAddress = inputOps.getRequiredInput("Please provide the New Address", "ERROR: Invalid Input!");
									}
									if (inputOps.getSelection("Do you want to update the Contact Info", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
										nContactInfo = inputOps.getValidatedEmail("Please provide the New Email Address", "ERROR: Invalid Input!\nMust contain '@' and '.' to be a valid email.");
									}
									if (inputOps.getSelection("Do you want to update the Member Type", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
										nMemberType = inputOps.getSelection("Select New Member Type", {"FreeMember", "PremiumMember"}, "ERROR: Invalid Member Type!");
									}

									// Updates member entry based on member type
									if (nMemberType == "FreeMember") {
										FreeMember updated(id, nName, nAddress, nContactInfo);
										memberRepo.updateMemberById(id, updated);
									} else if (nMemberType == "PremiumMember") {
										PremiumMember updated(id, nName, nAddress, nContactInfo);
										memberRepo.updateMemberById(id, updated);
									}
									break;
								}
								/**
								 * Member Menu [Case '5']
								 * Deletes a Member entry by ID.
								 */
								case '5': {
									// Prompts for member ID using InputHandlerOperation method
									int id = inputOps.getValidatedInt("Enter Member ID to Delete", "ERROR: Invalid Input!");

									// Confirms deletion before proceeding
									std::string confirmation = inputOps.getSelection("Confirm Deleting Member", {"yes", "no"}, "ERROR: Invalid Input!");
									if (confirmation == "no") {
										break;
									}

									// Checks if deletion was successful
									if (memberRepo.deleteMemberById(id)) {
										std::cout << "INFO: Member with ID " << id << " deleted successfully!" << std::endl;
									} else {
										std::cout << "INFO: No Member found with ID " << id << "!" << std::endl;
									}
									break;
								}
								/**
								 * Member Menu [Case '0']
								 * Returns to the main menu.
								 */
								case '0': {
									// Breaks member menu loop
									memberMenuLoop = false;
									break;
								}
								/**
								 * Member Menu [Case default]
								 * Handles invalid menu option input.
								 */
								default:
									// Displays error message
									std::cout << "ERROR: Invalid Option!\nChoose a valid menu option (0-5)." << std::endl;
							}
						}
						break;
					}
					/**
					 * Main Menu [Case '2']
					 * Displays book management options.
					 */
					case '2': {
						// Book Management Menu
						bool bookMenuLoop = true;  // Controls the book menu loop
						char bookMenuOption;       // Stores the user input for the book menu option
						
						while (bookMenuLoop) {
							// Displays the book menu options
							std::cout << "\nBook Menu:" << std::endl;
							std::cout << "1. Add New Book" << std::endl;
							std::cout << "2. Display All Books" << std::endl;
							std::cout << "3. Search Book By ID" << std::endl;
							std::cout << "4. Modify Book By ID" << std::endl;
							std::cout << "5. Delete Book By ID" << std::endl;
							std::cout << "0. Return to Main Menu" << std::endl;
							
							// Prompts the user for a menu option
							std::cout << "\nEnter your choice (0-5): ";
							std::cin >> bookMenuOption;
							
							std::cin.clear();             // Clears any error flag
							std::cin.ignore(1000, '\n');  // Discards up to 1000 characrers or until newline

							switch(bookMenuOption) {
								/**
								 * Book Menu [Case '1']
								 * Prompts the user to create a new Book entry.
								 */
								case '1': {
									// Prompts for generic book details using InputHandlerOperation method
									std::string isbn = inputOps.getRequiredInput("Please provide the ISBN of the Book", "ERROR: Invalid Input!");
									std::string title = inputOps.getRequiredInput("Please provide the Title of the Book", "ERROR: Invalid Input!");
									std::string author = inputOps.getRequiredInput("Please provide the Author of the Book", "ERROR: Invalid Input!");
									std::string genre = inputOps.getRequiredInput("Please provide the Genre of the Book", "ERROR: Invalid Input!");
									std::string publishedDate = inputOps.getRequiredInput("Please provide the Published Date of the Book", "ERROR: Invalid Input!"); // Apply regex
									std::string publisherDetails = inputOps.getRequiredInput("Please provide the Publisher Details of the Book", "ERROR: Invalid Input!"); // Apply regex

									// Prompts for book type using InputHandlerOperation method
									std::string bookType = inputOps.getSelection("Select Book Type", {"EBook", "ReferenceBook", "RegularBook"}, "ERROR: Invalid Book Type!");

									// Prompts for child attribute based on book type
									if (bookType == "EBook") {
										std::string childAttribute = inputOps.getSelection("Select EBook Format", {"PDF", "EPUB", "MOBI"}, "ERROR: Invalid Book Format!");
										EBookFormat eBookFormat = enumOps.mapToEBookFormat(childAttribute);
										EBook eBook(0, isbn, title, author, genre, publishedDate, publisherDetails, eBookFormat);
										
										// Confirms before adding EBook
										std::string confirmation = inputOps.getSelection("Confirm Adding EBook to Database", {"yes", "no"}, "ERROR: Invalid Input!");
										if (confirmation == "yes") {
											bookRepo.addBook(eBook, bookType, childAttribute);
										}
									} else if (bookType == "ReferenceBook") {
										std::string childAttribute = inputOps.getSelection("Select Reference Type", {"HISTORICAL", "SCIENTIFIC", "GEOGRAPHIC", "DICTIONARY"}, "ERROR: Invalid Refernece Type!");
										ReferenceType referenceType = enumOps.mapToReferenceType(childAttribute);
										ReferenceBook referenceBook(0, isbn, title, author, genre, publishedDate, publisherDetails, referenceType);
										
										// Confirms before adding ReferenceBook
										std::string confirmation = inputOps.getSelection("Confirm Adding ReferenceBook to Database", {"yes", "no"}, "ERROR: Invalid Input!");
										if (confirmation == "yes") {
											bookRepo.addBook(referenceBook, bookType, childAttribute);
										}
									} else if (bookType == "RegularBook") {
										std::string childAttribute = inputOps.getSelection("Select Cover Type", {"HARD_COVER", "PAPERBACK"}, "ERROR: Invalid Reference Type!");
										CoverType coverType = enumOps.mapToCoverType(childAttribute);
										RegularBook regularBook(0, isbn, title, author, genre, publishedDate, publisherDetails, coverType);
										
										// Confirms before adding RegularBook
										std::string confirmation = inputOps.getSelection("Confirm Adding RegularBook to Database", {"yes", "no"}, "ERROR: Invalid Input!");
										if (confirmation == "yes") {
											bookRepo.addBook(regularBook, bookType, childAttribute);
										}
									}
									break;
								}
								/**
								 * Book Menu [Case '2']
								 * Displays all books from the database.
								 */
								case '2': {
									// Initializes vector to retrieve books to display
									std::vector<Book*> books = bookRepo.getAllBooks();

									// Checks if the vector is empty
									if (books.empty()) {
										std::cout << "INFO: No Books found in the Database!" << std::endl;
									} else {
										std::cout << "\n--- All Books ---" << std::endl;
										for (Book *book : books) {
											book->displayDetails();
											std::cout << "\n-----------------" << std::endl;
											delete book; // Frees memory	
										}
									}
									break;
								}
								/**
								 * Book Menu [Case '3']
								 * Searches for a Book entry by ID.
								 */
								case '3': {
									// Prompts for book ID using InputHandlerOperation method
									int id = inputOps.getValidatedInt("Enter Book ID to Search", "ERROR: Invalid Input!");
									Book *book = bookRepo.getBookById(id);

									// Checks if a book exists
									if (book) {
										book->displayDetails();
										std::cout << "\n-----------------" << std::endl;
										delete book; // Frees memory
									} else {
										std::cout << "INFO: No book found with ID " << id << "!" << std::endl;
									}
									break;
								}
								/**
								 * Book Menu [Case '4']
								 * Modifies an existing Book entry by ID.
								 */
								case '4': {
									// Prompts for book ID using InputHandlerOperation method
									int id = inputOps.getValidatedInt("Enter Book ID to Update", "ERROR: Invalid Input!");

									// Checks if book does not exist
									Book *existing = bookRepo.getBookById(id);
									if (!existing) {
										std::cout << "INFO: No Book found with ID " << id << "!" << std::endl;
										break;
									}
									
									// Shows current details before prompts
									existing->displayDetails();
									
									// Preserves current values to avoid empty defaults
									std::string nIsbn = existing->getIsbn();
									std::string nTitle = existing->getTitle();
									std::string nAuthor = existing->getAuthor();
									std::string nGenre = existing->getGenre();
									std::string nPublishedDate = existing->getPublishedDate();
									std::string nPublisherDetails = existing->getPublisherDetails();
									std::string nBookType = existing->getType();
									std::string nChildAttribute = existing->getAttribute();

									delete existing; // Frees memory

									// Prompts for updated book details using InputHandlerOperation method
									if (inputOps.getSelection("Do you want to update the ISBN", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
										nIsbn = inputOps.getRequiredInput("Please provide the New ISBN", "ERROR: Invalid Input!");
									}
									if (inputOps.getSelection("Do you want to update the Title", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
										nTitle = inputOps.getRequiredInput("Please provide the New Title", "ERROR: Invalid Input!");
									}
									if (inputOps.getSelection("Do you want to update the Author", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
										nAuthor = inputOps.getRequiredInput("Please provide the New Author", "ERROR: Invalid Input!");
									}
									if (inputOps.getSelection("Do you want to update the Genre", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
										nGenre = inputOps.getRequiredInput("Please provide the New Genre", "ERROR: Invalid Input!");
									}
									if (inputOps.getSelection("Do you want to update the Published Date", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
										nPublishedDate = inputOps.getRequiredInput("Please provide the New Published Date", "ERROR: Invalid Input!");
									}
									if (inputOps.getSelection("Do you want to update the Publisher Details", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
										nPublisherDetails = inputOps.getRequiredInput("Please provide the New Publisher Details", "ERROR: Invalid Input!");
									}
									if (inputOps.getSelection("Do you want to update the Book Type", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
										nBookType = inputOps.getSelection("Select New Book Type", {"EBook", "ReferenceBook", "RegularBook"}, "ERROR: Invalid Book Type!");
									}
									
									// Updates book entry based on book type and child attribute
									if (nBookType == "EBook") {
										if (inputOps.getSelection("Do you want to update the Attribute", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
											nChildAttribute = inputOps.getSelection("Select EBook Format", {"PDF", "EPUB", "MOBI"}, "ERROR: Invalid Book Format!");
										}
										EBookFormat eBookFormat = enumOps.mapToEBookFormat(nChildAttribute);
										EBook updated(id, nIsbn, nTitle, nAuthor, nGenre, nPublishedDate, nPublisherDetails, eBookFormat);
										bookRepo.updateBookById(id, updated, nBookType, nChildAttribute);

									} else if (nBookType == "ReferenceBook") {
										if (inputOps.getSelection("Do you want to update the Attribute", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
												nChildAttribute = inputOps.getSelection("Select New Reference Type", {"HISTORICAL", "SCIENTIFIC", "GEOGRAPHIC", "DICTIONARY"}, "ERROR: Invalid Refernece Type!");
										}
										ReferenceType referenceType = enumOps.mapToReferenceType(nChildAttribute);
										ReferenceBook updated(id, nIsbn, nTitle, nAuthor, nGenre, nPublishedDate, nPublisherDetails, referenceType);
										bookRepo.updateBookById(id, updated, nBookType, nChildAttribute);

									} else if (nBookType == "RegularBook") {
										if (inputOps.getSelection("Do you want to update the Attribute", {"yes", "no"}, "ERROR: Invalid Input!") == "yes") {
												nChildAttribute = inputOps.getSelection("Select Cover Type", {"HARD_COVER", "PAPERBACK"}, "ERROR: Invalid Reference Type!");
										}
										CoverType coverType = enumOps.mapToCoverType(nChildAttribute);
										RegularBook updated(id, nIsbn, nTitle, nAuthor, nGenre, nPublishedDate, nPublisherDetails, coverType);
										bookRepo.updateBookById(id, updated, nBookType, nChildAttribute);
									} 
									break;
								}
								/**
								 * Book Menu [Case '5']
								 * Deletes a Book entry by ID.
								 */
								case '5': {
									// Prompts for book ID using InputHandlerOperation method
									int id = inputOps.getValidatedInt("Enter Book ID to Delete", "ERROR: Invalid Input!");

									// Confirms deletion before proceeding
									std::string confirmation = inputOps.getSelection("Confirm Deleting Book", {"yes", "no"}, "ERROR: Invalid Input!");
									if (confirmation == "no") {
										break;
									}

									// Checks if deletion was successful
									if (bookRepo.deleteBookById(id)) {
										std::cout << "INFO: Book with ID " << id << " deleted successfully!" << std::endl;
									} else {
										std::cout << "INFO: No Book found with ID " << id << "!" << std::endl;
									}
									break;
								}
								/**
								 * Book Menu [Case '0']
								 * Returns to the main menu.
								 */
								case '0': {
									// Breaks book menu loop
									bookMenuLoop = false;
									break;
								}
								/**
								 * Book Menu [Case default]
								 * Handles invalid menu option input.
								 */
								default:
									// Displays error message
									std::cout << "ERROR: Invalid Option!\nChoose a valid menu option (0-5)." << std::endl;
							}
						}
						break;
					}
					/**
					 * Main Menu [Case '3'] - Displays the transaction menu.
					 */
					case '3': {
						// Transaction Management Menu
						bool transactionMenuLoop = true;  // Controls the transaction menu loop
						char transactionMenuOption;       // Stores the user input for the transaction menu option

						while (transactionMenuLoop) {
							// Displays the transaction menu options
							std::cout << "\nTransaction Menu:" << std::endl;
							std::cout << "1. Record New Borrow Transaction" << std::endl;
							std::cout << "2. Display All Transactions" << std::endl;
							std::cout << "3. Search Transaction By ID" << std::endl;
							std::cout << "4. Mark Transaction As Returned" << std::endl;
							std::cout << "5. View Member Fees & Late Books" << std::endl;
							std::cout << "0. Return to Main Menu" << std::endl;

							// Prompts the user for a menu option
							std::cout << "\nEnter your choice (0-5): ";
							std::cin >> transactionMenuOption;
							
							std::cin.clear();             // Clears any error flag
							std::cin.ignore(1000, '\n');  // Discards up to 1000 characrers or until newline

							switch(transactionMenuOption) {
								/**
								 * Transaction Menu [Case '1']
								 * Prompts the user to create a new Transaction entry.
								 */
								case '1': {
									// Prompts for member and book ID using InputHandlerOperation method
									int memberId = inputOps.getValidatedInt("Enter Premium Member ID", "ERROR: Invalid Input!");
									int bookId = inputOps.getValidatedInt("Enter Book ID to Borrow", "ERROR: Invalid Input!");

									// Validates member type (only PremiumMembers can borrow)
									Member *member = memberRepo.getMemberById(memberId);
									if (!member || member->getType() != "PremiumMember") {
										std::cout << "ERROR: Only Premium Members can borrow books!" << std::endl;
										delete member; // Frees memory
										break;
									}

									// Validates book type (ReferenceBooks cannot be borrowed)
									Book *book = bookRepo.getBookById(bookId);
									if (!book || book->getType() == "ReferenceBook") {
										std::cout << "ERROR: This book cannot be borrowed!" << std::endl;
										delete book;    // Frees memory
										delete member;  // Frees memory
										break;
									}

									// Prompts for the rest of the transaction details using InputHandlerOperation method
									std::string borrowDate = DateHandlerOperation::getCurrentDate();
									std::string dueDate = DateHandlerOperation::calculateDueDate(borrowDate, 14); 

									// Creates and records new transaction
									Transaction transaction(0, memberId, bookId, borrowDate, dueDate, "", 0.0);
									transactionRepo.addTransaction(transaction);

									delete book;    // Frees memory
									delete member;  // Frees memory
									break;
								}
								/**
								 * Transaction Menu [Case '2']
								 * Displays all transactions from the database.
								 */
								case '2': {
									// Initializes vector to retrieve transactions to display
									std::vector<Transaction*> transactions = transactionRepo.getAllTransactions();

									// Checks if the vector is empty
									if (transactions.empty()) {
										std::cout << "INFO: NO transactions found!" << std::endl;
									} else {
										std::cout << "\n--- All Transactions ---" << std::endl;
										for (Transaction *transaction : transactions) {
											transaction->displayDetails();
											std::cout << "\n-----------------" << std::endl;
											delete transaction; // Frees memory
										}
									}
								}
								/**
								 * Transaction Menu [Case '3']
								 * Searches for a Transaction entry by ID.
								 */
								case '3': {
									// Prompts for transaction ID using InputHandlerOperation method
									int id = inputOps.getValidatedInt("Enter Transaction ID to Search", "ERROR: Invalid Input!");
									Transaction *transaction = transactionRepo.getTransactionById(id);

									// Checks if a transaction exists
									if (transaction) {
										transaction->displayDetails();
										std::cout << "\n-----------------" << std::endl;
										delete transaction; // Frees memory
									} else {
										std::cout << "INFO: No transaction found with ID " << id << "!" << std::endl;
									}
									break;
								}
								/**
								 * Transaction Menu [Case '4']
								 * Marks Transaction entry as returned by ID.
								 */
								case '4': {
									// Prompts for transaction ID using InputHandlerOperation method
									int id = inputOps.getValidatedInt("Enter Transaction ID to Mark Returned", "Error: Invalid Input!");
									Transaction *transaction = transactionRepo.getTransactionById(id);

									// Checks if transaction does not exist
									if (!transaction) {
										std::cout << "INFO: No transaction found with ID " << id << "!" << std::endl;
										break;
									}

									// Sets return date to current date
									std::string returnDate = DateHandlerOperation::getCurrentDate();

									/** TODO: Replace placeholder member with actual member lookup */
									PremiumMember member(0, "", "", "");

									// Calculates fees based on the due date and the return date
									double fee = member.calculateFees(transaction->getDueDate(), returnDate);

									// Updates transaction with return date and fee
									if (transactionRepo.setReturnDateAndFee(id, returnDate, fee)) {
										std::cout << "INFO: Transaction marked as returned. Fee: $" << fee << std::endl;
									} else {
										std::cout << "ERROR: Failed to update transaction!" << std::endl;
									}

									delete transaction; // Frees memory
									break;
								}
								/**
								 * Transaction Menu [Case '5']
								 * Displays member fees & late books.
								 */
								case '5': {
									// Prompts for premium member ID using InputHandlerOperation method
									int memberId = inputOps.getValidatedInt("Enter Premium Member ID", "ERROR: Invalid Input!");

									// Calculates total fees for member
									double totalFees = transactionRepo.getTotalFeesForMember(memberId);

									// Fetches IDs of late books for member
									std::vector<int> lateBooks = transactionRepo.getLateBooksIdsForMember(memberId, DateHandlerOperation::getCurrentDate());

									// Displays member account summary
									std::cout << "\n--- Member Account ---" << std::endl;
									std::cout << "Total Fees: $" << totalFees << std::endl;

									// Displays late books if any
									if (lateBooks.empty()) {
										std::cout << "INFO: No late books!" << std::endl;
									} else {
										std::cout << "Late Books:" << std::endl;
										for (int bookId : lateBooks) {
											Book *book = bookRepo.getBookById(bookId);
											if (book) {
												book->displayDetails();
												delete book; // Frees memory
											}
										}
									}
									break;
								}
								/**
								 * Transaction Menu [Case '0']
								 * Returns to the main menu.
								 */
								case '0': {
									// Breaks transaction menu loop
									transactionMenuLoop = false;
									break;
								}
								/**
								 * Transaction Menu [Case default]
								 * Handles invalid menu option input.
								 */
								default:
									// Displays error message
									std::cout << "ERROR: Invalid Option!\nChoose a valid menu option (0-5)." << std::endl;
							}
						}
						break;
					}
					/**
					 * Main Menu [Case '4']
					 * Displays the user manual.
					 */
					case '4': {
						displayUserManual();
						break;
					}
					/**
					 * Main Menu [Case '0']
					 * Exits the main menu loop and the program.
					 */
					case '0': {
						std::cout << "Exiting the program..." << std::endl;
						std::cin.get();

						// Breaks main menu loop
						mainMenuLoop = false;
						break;
					}
					/**
					 * Main Menu [Case default]
					 * Handles invalid menu option input.
					 */
					default:
						// Displays error message
						std::cout << "ERROR: Invalid Option!\nChoose a valid menu option (0-4)." << std::endl;
				}
			}
			// Displays exit message after exiting
			std::cout << "Thank you for using the Library Management System.\n" << std::endl;

			// Breaks login loop (session)
			loginLoop = false;
			break;
	
		}
		// Checks if login attempts reached 3
		if (loginAttempts == 3) { 
			std::cout << "INFO: If you do not have credentials to log in - contact the IT Admin.\nIf you forgot your credentials - contact the IT Admin." << std::endl;
		
		// Checks if login attempts reached 5 or more
		} else if (loginAttempts >= 5) {
			std::cout << "WARNING: Maximum login attempts reached - IT Admin was notified.\nProgram will now end..." << std::endl;
			
			// Breaks login loop (session)
			loginLoop = false;
		}
	}
	return 0;
}