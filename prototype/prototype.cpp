// Library Management System

#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <memory>

// Classes


//############################################################################################################################################

// ~ Abstract Virtual (Interface) Borrowable ~

class Borrowable {
	public:
		// Virtual destructor
		virtual ~Borrowable() = default;

		// Defines rules for borrowing
		virtual int maxBorrowDays() const = 0; // 14 days max
		virtual bool borrowableByFree() const = 0; // should be false
		virtual bool borrowableByPremium() const = 0; // should be true

		// https://www.geeksforgeeks.org/cpp/date-and-time-parsing-in-cpp/
		// TODO: Implement virtual functions that records the borrow and return time
		virtual std::chrono::system_clock::time_point borrowBook() = 0;
		virtual std::chrono::system_clock::time_point returnBook() = 0;

};

//############################################################################################################################################

// Absract Base Class for Book

class Book {
	protected:
		std::string isbn;
		std::string title;
		std::string author;
		// std::string genre;
		std::string publishedDate;
		std::string publisherDetails;
	public:
		// Default constructor - explicit
		Book() = default;

		// Virtual destructor 
		virtual ~Book() {
			std::cout << "Book object deleted." << std::endl;
		};
		
		// Parameterized constructor
		Book(const std::string &isbn, const std::string &title, const std::string &author, const std::string &publishedDate, const std::string &publisherDetails)
			: isbn(isbn), title(title), author(author), publishedDate(publishedDate), publisherDetails(publisherDetails) {}

		// Getters
		std::string getIsbn() {
			return isbn;
		}	
		std::string getTitle() {
			return title;
		}
		std::string getAuthor() {
			return author;
		}
		std::string getPublishedDate() {
			return publishedDate;
		}
		std::string getPublisherDetails() {
			return publisherDetails;
		}
};

//############################################################################################################################################

// Enums for specific attributes

// Enum for RegularBook cover type
enum class CoverType {
	HARD_COVER,
	PAPERBACK
};

// Enum for EBook format type
enum class EBookFormat {
	PDF,
	EPUB,
	MOBI
};

// Enum for ReferenceBook type
enum class ReferenceType {
	HISTORICAL,
	SCIENTIFIC,
	GEOGRAPHIC,
	DICTIONARY
};

//############################################################################################################################################

// Derived Classes of Book Class

// (isBorrowable = true) - PhysicalCatalogue
class RegularBook : public Book, public Borrowable {
	private:
		// Child specific attributes - physical cover type (e.g., HARD_COVER, PAPERBACK)
		CoverType coverType;
	public:
		// Parameterized constructor
		RegularBook(const std::string &isbn, const std::string &title, const std::string &author, const std::string &publishedDate, const std::string &publisherDetails, CoverType CoverType)
			: Book(isbn, title, author, publishedDate, publisherDetails), coverType(coverType) {}

		// Virtual destructor
		virtual ~RegularBook() {
			std::cout << "RegularBook object deleted." << std::endl;
		}

		// Override method that returns the maximum of borrow days
		int maxBorrowDays() const override {
			return 14;
		}

		// Override method that returns false to not allow free members to borrow it
		bool borrowableByFree() const override {
			return false;
		}

		// Override method that returns true to allow premium members to borrow it
		bool borrowableByPremium() const override {
			return true;
		}

		// TODO: Implement override methods for borrow and return
		std::chrono::system_clock::time_point borrowBook() override {
			std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
			// Returns the current time when the book was borrowed - not when it is due
			return currentTime;
		}

		std::chrono::system_clock::time_point returnBook() override {
			std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
			// Returns the current time when the book was returned
			return currentTime;
		}

		// Converts CoverType to string
		std::string convertEnumToString(CoverType coverType) {
			switch (coverType) {
				case CoverType::HARD_COVER:
					return "Hard";
				case CoverType::PAPERBACK:
					return "Paperback";
				default:
					return "Unknown";	
			}
		}

		// displayDetails()
};

// (isBorrowable = true) - OnlineCatalogue
class EBook : public Book, public Borrowable {
	private:
		// Child specific attributes - ebook format (e.g., PDF, EPUB, MOBI)
		EBookFormat eBookFormat; 
	public:
		// Parameterized constructor
		EBook(const std::string &isbn, const std::string &title, const std::string &author, const std::string &publishedDate, const std::string &publisherDetails, EBookFormat eBookFormat)
			: Book(isbn, title, author, publishedDate, publisherDetails), eBookFormat(eBookFormat) {}
		
		// Virtual destructor
		virtual ~EBook() {
			std::cout << "EBook object deleted." << std::endl;
		}	

		// Override method that returns the maximum of borrow days
		int maxBorrowDays() const override {
			return 14;
		}

		// Override method that returns false to not allow free members to borrow it
		bool borrowableByFree() const override {
			return false;
		}

		// Override method that returns true to allow premium members to borrow it
		bool borrowableByPremium() const override {
			return true;
		}

		// TODO: Implement override methods for borrow and return
		std::chrono::system_clock::time_point borrowBook() override {
			std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
			// Returns the current time when the book was borrowed - not when it is due
			return currentTime;
		}

		std::chrono::system_clock::time_point returnBook() override {
			std::chrono::system_clock::time_point currentTime = std::chrono::system_clock::now();
			// Returns the current time when the book was returned
			return currentTime;
		}

		// Converts EBookFormat to string
		std::string convertEnumToString(EBookFormat eBookFormat) {
			switch (eBookFormat) {
				case EBookFormat::PDF:
					return "PDF";
				case EBookFormat::EPUB:
					return "EPUB";
				case EBookFormat::MOBI:
					return "MOBI";	
				default:
					return "Unknown";		
			}
		}

		// displayDetails()
};

// (isBorrowable = false)
class ReferenceBook : public Book {
	private:
		// Child specific attributes - reference type (e.g., HISTORICAL, SCIENTIFIC)
		ReferenceType referenceType;
	public:
		// Parameterized constructor
		ReferenceBook(const std::string &isbn, const std::string &title, const std::string &author, const std::string &publishedDate, const std::string &publisherDetails, ReferenceType referenceType)
			: Book(isbn, title, author, publishedDate, publisherDetails), referenceType(referenceType) {}

		// Virtual destructor
		virtual ~ReferenceBook() {
			std::cout << "ReferenceBook object deleted." << std::endl;
		}

		// Converts ReferenceType to string
		std::string convertEnumToString(ReferenceType ReferenceType) {
			switch (referenceType) {
				case ReferenceType::HISTORICAL:
					return "Historical";
				case ReferenceType::SCIENTIFIC:
					return "Scientific";
				case ReferenceType::GEOGRAPHIC:
					return "Geographic";
				case ReferenceType::DICTIONARY:
					return "Dictionary";
				default:
					return "Unknown";			
			}
		}

		// displayDetails()
};

//############################################################################################################################################

// Abstract Base Class for Member

class Member {
	protected:
		std::string memberId;
		std::string name;
		std::string address;
		std::string contactInfo; // phone number or email (regex)
	public:
		// Default constructor
		Member() = default;

		// Parameterized constructor
		Member(const std::string &memberId, const std::string &name, const std::string &address, const std::string &contactInfo) 
			: memberId(memberId), name(name), address(address), contactInfo(contactInfo) {}

		// Virtual destructor
		virtual ~Member() {
			std::cout << "Member object was deleted." << std::endl;
		}	
		
		// Getters
		std::string getMemberId() {
			return memberId;
		}
		std::string getName() {
			return name;
		}
		std::string getAddress() {
			return address;
		}
		std::string getContactInfo() {
			return contactInfo;
		}
		
		// Setters
		void setName(std::string name) {
			this->name = name;
		}
		void setAddress(std::string address) {
			this->address = address;
		}
		void setContactInfo(std::string contactInfo) {
			this->contactInfo = contactInfo;
		}
		
		// Pure virtual functions
		void virtual displayDetails() = 0;
		std::string virtual toString() = 0;
		
		// bool upgradeableToPremium() = 0; // false if premium - true if free
		// bool downgradeableToFree() = 0; // false if free or premium and outstanding balance and books not returned - true if premium no outstanding balance and all books returned
};

//############################################################################################################################################

// Derived Classes of Member Class

class FreeMember : public Member {
	// private:
		//
	public:
		// Parameterized constructor
		FreeMember(const std::string &memberId, const std::string &name, const std::string address, const std::string contactInfo)
			: Member(memberId, name, address, contactInfo) {}
		
		// Virtual destructor
		virtual ~FreeMember() {
			std::cout << "FreeMember object was deleted." << std::endl;
		}

		// Overridden method that displays the details of the FreeMember instance
		void displayDetails() override {
			std::cout << "[Free Member]\nID:" << memberId <<
				"Name: " << name <<
				"Address: " << address <<
				"Contact Info: " << contactInfo << std::endl;
		}
		
		// Overridden method that returns the string version of the FreeMember instance
		std::string toString() override {
			return memberId + ", " + name + ", " + address + ", " + contactInfo;
		}
};

class PremiumMember : public Member {
	private:
		std::vector<std::shared_ptr<Borrowable>> borrowedBooks; // Composition - Polymorphism
	public:
		// Parameterized constructor
		PremiumMember(const std::string &memberId, const std::string &name, const std::string address, const std::string contactInfo) 
			: Member(memberId, name, address, contactInfo) {}
		
		// Virtual destructor
		virtual ~PremiumMember() {
			std::cout << "PremiumMember object was deleted." << std::endl;
		}

		// Overridden method to display the details of the PremiumMember instance
		void displayDetails() override {
			std::cout << "[Premium Member]\nID:" << memberId <<
			"Name: " << name <<
			"Address: " << address <<
			"Contact Info: " << contactInfo << std::endl;
		}

		// Overridden method that returns the string version of the FreeMember instance
		std::string toString() override {
			return memberId + ", " + name + ", " + address + ", " + contactInfo;
		}
		// TODO: Implement a loop logic that also includes the borrowed books in the toString() method
};

//############################################################################################################################################

// Enum for Transaction type
enum class TransactionType {
	REGISTRATION,
	BORROW,
	RETURN,
	FINE
};

//############################################################################################################################################

// Class for Transaction
class Transaction {
	private:
		// Transaction specific attributes
		int transactionId;
		TransactionType transactionType;
		
		// Direct associations
		std::shared_ptr<Member> member;
		std::shared_ptr<Book> book;

		// Timestamps
		// TODO: Implement time related Transaction fields
		std::chrono::system_clock::time_point timestamp;
		std::chrono::system_clock::time_point dueDate;
		std::chrono::system_clock::time_point returnDate;

		// Status
		double fineAmount;
		bool overdue;
		std::string transactionDetails;
	public:
		// Parameterized constructor
		Transaction(int transactionId, Transaction transactionType, std::shared_ptr<Member> member, std::shared_ptr<Book> book = nullptr)
			: transactionId(transactionId), member(member), book(book), timestamp(std::chrono::system_clock::now()), fineAmount(0.0), overdue(false) {}
		
		
		// Getters
		int getTransactionId() {
			return transactionId;
		}
		TransactionType getType() {
			return transactionType;
		}
		// Time specific getters
		// TODO: Implement time related Transaction methods
		std::chrono::system_clock::time_point getTimestamp() {
			return timestamp;
		}
		std::chrono::system_clock::time_point getDueDate() {
			return dueDate;
		}
		std::chrono::system_clock::time_point getReturnDate() {
			return returnDate;
		}
		double getFineAmount() {
			return fineAmount;
		}
		bool isOverdue() {
			return overdue;
		}
		std::string getTransactionDetails() {
			return transactionDetails;
		}

		// Setters - should not be modified / used only at creation time
		void setDueDate(std::chrono::system_clock::time_point due) {
			dueDate = due;
		}
		void setReturnDate(std::chrono::system_clock::time_point ret) {
			returnDate = ret;
			overdue = (returnDate > dueDate);
		}
		void setFineAmount(double fine) {
			fineAmount = fine;
		}
		void setTransactionDetails(const std::string &transaction) {
			transactionDetails = transaction;
		}

		// Calculates fine based on overdue days
		void calculateFine(double dailyOverdueRate) {
			if (overdue) {
				int daysOverdue = std::chrono::duration_cast<std::chrono::hours>(returnDate - dueDate).count() /24;
				fineAmount = daysOverdue * dailyOverdueRate;
			}
		}

		// Converts TransactionType to string
		std::string convertEnumToString(TransactionType transactionType) {
			switch (transactionType) {
				case TransactionType::REGISTRATION:
					return "Regstration";
				case TransactionType::BORROW:
					return "Borrow";
				case TransactionType::RETURN:
					return "Return";
				case TransactionType::FINE:
					return "Fine";
				default:
					return "Unknown";			
			}
		}

		void displayDetails() {
			std::cout << "Transaction ID: " << transactionId <<
				"\nType: " << convertEnumToString(transactionType) <<
				"\nMember: " << (member ? member->getName() : "None") <<
				"\nBook: " << (book ? book->getTitle() : "None") <<
				"\nFine: " << fineAmount <<
				"\nOverdue: " << (overdue ? "Yes" : "No") <<
				"\nDetails: " << transactionDetails << std::endl;
		}
};

//############################################################################################################################################

// // Derived Classes of Transaction

// class RegistrationTransaction : public Transaction {
// 	private:
// 	//
// 	public:
// 	//
// };

// class BookTransaction : public Transaction {
// 	private:
// 	//
// 	public:
// 	//
// };

//############################################################################################################################################

// Class for TransactionRecords
class TransactionRecords {
	private:
		std::vector <Transaction> transactions;
	public:
		// Method that adds a transaction to the transaction log
		void addTransaction(const Transaction &transaction) {
			transactions.push_back(transaction);
		}

		// getAllTransactions()

		// getTransactionsForMember()

		// getTransactionsForBook()
};

//############################################################################################################################################

// Class for Database - DESIGN PATTERN (SINGLETON)
class DatabaseHandlerOperation {
	private:
	// TODO: Implement schema

	public:
	//

	// TODO: Implement public methods (CRUD)

	bool authenticateUser(const std::string &username, const std::string &password) {
		bool authenticated = false;
		// TODO: Implement authentication logic

		return authenticated;
	}

};

//############################################################################################################################################

// Class for Validation - GENERICS + DESIGN PATTERN (SINGLETON)
class InputHandlerOperation {
	// private:
	//
	public:
		// Reads a full line from the input stream into a string
		void readInputLine(std::istream &inputStream, std::string &output) {
			std::ws(inputStream);
			std::getline(inputStream, output);
		}
		
		// Prompts the user for input and ensures the response is not empty
		std::string getRequiredInput(const std::string &prompt, const std::string &error) {
			std::string userInput;
			std::cout << prompt << ": ";
			readInputLine(std::cin, userInput); // Reads the full line of the input
			while (userInput.empty()) {
				std::cout << error << ": ";
				readInputLine(std::cin, userInput);
			}
			return userInput; // Returns the validated input
		}


};

//############################################################################################################################################

// Utility function to display the user manual
void displayUserManual() {
	std::cout << "# Library Management System" << std::endl;
}

//############################################################################################################################################

//--------------------------------------------------------------------------------------------------------------------------

// Note:
// isBorrowable attribute can be made into an interface "Borrowable"

//--------------------------------------------------------------------------------------------------------------------------

// Main Flow

// Clerk Logs into the system with their Username and Password

// - System - checks the Database for the credentials

// If entry not found send error message and return to the Login Screen

// If entry found redirect to the Main Menu (Guide, Member System, Book System, Transaction System, Exit)

// - Add a new Book [C - Create]
// - Display Books [R - Read]
// - Search for a Book [U - Update]
// - Delete a Book [D - Delete]

// - Add a New Member [C - Create]
// - Display Members [R - Read]
// - Search for a Member [U - Update] --> If found (able to modify)
// - Delete a Member [D - Delete]


// Borrow a Book
// Return a Book
// Fine Payments
// ETC.

int main() {

	DatabaseHandlerOperation databaseOps;
	InputHandlerOperation inputOps;

	std::string username;  // Stores the user input for the username
	std::string password;  // Stores the user input for the password

	int loginAttempts = 0;  // Stores the login attempts
	bool loginLoop = true;  // Controls the login loop

	bool mainMenuLoop = true;  // Controls the main menu loop
	char mainMenuOption;       // Stores the user input for the main menu option

	// Displays the name of the program
	std::cout << "\n--- Library Management System ---\n" << std::endl;

	while (loginLoop) {
		// std::cout << "Please provide your login: ";
		// Calls InputHandlerOperation method to retrieve the username from the user
		username = inputOps.getRequiredInput("Please provide your login: ", "WARNING: Invalid Input!");

		// std::cout << "Please enter you password: ";
		// Calls InputHandlerOperation method to retrieve the password from the user
		password = inputOps.getRequiredInput("Please enter you password: ", "WARNING: Invalid Input!");

		// Checks if the credentials from the user match an authenticated user
		if (!databaseOps.authenticateUser(username, password)) {

			std::cout << "WARNING: Invalid Input!..." << std::endl;
			loginAttempts++; // Increments login attempts if credentials do not match

		} else {

			std::cout << "SUCCESS: Valid input! Welcome to the Library Management System" << std::endl;

			while (mainMenuLoop) {
				// Displays the main menu options
				std::cout << "\nMain Menu:" << std::endl;
				std::cout << "1. Member Management" << std::endl;
				std::cout << "2. Book Management" << std::endl;
				std::cout << "3. Transaction Management" << std::endl;
				std::cout << "4. Display User Manual" << std::endl;
				std::cout << "0. Save & Exit" << std::endl;
				
				// Prompts the user for a menu option
				std::cout << "\nEnter your choice (0-4): ";
				std::cin >> mainMenuLoop;
				
				std::cin.clear();             // Clears any error flag
				std::cin.ignore(1000, '\n');  // Discards up to 1000 characrers or until newline

				switch(mainMenuOption) {
					case '1': {
						// Member Management Menu
						break;
					}
					case '2': {
						// Book Management Menu
						break;
					}
					case '3': {
						// Transaction Management Menu
						break;
					}
					case '4': {
						// Display User Management
						displayUserManual();
						break;
					}
					case '0': {
						// TODO: Implement the syncing of the local data to the database
						break;
					}
					default:
						// Handles invalid main menu input
						std::cout << "ERROR: Invalid Option!\nChoose a valid menu option (0-4)." << std::endl;
					
				}
			}
			// Displays an exit message after saving and exiting
			std::cout << "Thank you for using the Library Management System.\n" << std::endl;
			loginLoop = false;
			break;
	
		}
		// Checks if the login attempts reached 3
		if (loginAttempts == 3) { 
			std::cout << "INFO: If you do not have credentials to log in - contact the IT Admin.\nIf you forgot your credentials - contact the IT Admin." << std::endl;
		
		// Checks if the login attempts reached 5 or more
		} else if (loginAttempts >= 5) {
			std::cout << "WARNING: Maximum login attempts reached - IT Admin was notified.\nProgram will now end..." << std::endl;

		}
	}

	return 0;
}