#include <bits/stdc++.h>
using namespace std;


// Book Class to represent individual books
class Book {
private:
    int id;
    string title;
    string author;
    bool isIssued;

public:
    Book(int id, string title, string author) {
        this->id = id;
        this->title = title;
        this->author = author;
        this->isIssued = false;
    }

    // Getters
    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    bool getIssueStatus() const { return isIssued; }

    // Setters
    void setIssueStatus(bool status) { isIssued = status; }
};

// Library Class to manage the collection of books
class Library {
private:
    vector<Book> inventory;

    // Helper function to find a book's index by its ID
    int findBookIndex(int id) {
        for (size_t i = 0; i < inventory.size(); i++) {
            if (inventory[i].getId() == id) {
                return i;
            }
        }
        return -1;
    }

public:
    // Add a new book to the library
    void addBook() {
        int id;
        string title, author;

        cout << "\nEnter Book ID: ";
        cin >> id;
        
        if (findBookIndex(id) != -1) {
            cout << "Error: A book with ID " << id << " already exists!\n";
            return;
        }

        cout << "Enter Book Title: ";
        getline(cin >> ws, title); // ws consumes any leading whitespace/newlines
        cout << "Enter Author Name: ";
        getline(cin >> ws, author);

        inventory.push_back(Book(id, title, author));
        cout << "\n[Success] Book added successfully!\n";
    }

    // Display all books in a formatted table
    void displayBooks() {
        if (inventory.empty()) {
            cout << "\nThe library is currently empty.\n";
            return;
        }

        cout << "\n===============================================================\n";
        cout << left << setw(10) << "Book ID" 
             << setw(25) << "Title" 
             << setw(20) << "Author" 
             << "Status" << endl;
        cout << "===============================================================\n";

        for (const auto& book : inventory) {
            cout << left << setw(10) << book.getId() 
                 << setw(25) << book.getTitle() 
                 << setw(20) << book.getAuthor() 
                 << (book.getIssueStatus() ? "Issued" : "Available") << endl;
        }
        cout << "===============================================================\n";
    }

    // Search for a specific book by ID
    void searchBook() {
        int id;
        cout << "\nEnter Book ID to search: ";
        cin >> id;

        int index = findBookIndex(id);
        if (index != -1) {
            const Book& book = inventory[index];
            cout << "\n--- Book Found ---\n";
            cout << "ID:      " << book.getId() << "\n";
            cout << "Title:   " << book.getTitle() << "\n";
            cout << "Author:  " << book.getAuthor() << "\n";
            cout << "Status:  " << (book.getIssueStatus() ? "Issued" : "Available") << "\n";
        } else {
            cout << "\n[Error] Book not found.\n";
        }
    }

    // Issue a book to a user
    void issueBook() {
        int id;
        cout << "\nEnter Book ID to issue: ";
        cin >> id;

        int index = findBookIndex(id);
        if (index != -1) {
            if (inventory[index].getIssueStatus()) {
                cout << "\n[Warning] Sorry, this book is already issued.\n";
            } else {
                inventory[index].setIssueStatus(true);
                cout << "\n[Success] Book issued successfully!\n";
            }
        } else {
            cout << "\n[Error] Book not found.\n";
        }
    }

    // Return an issued book
    void returnBook() {
        int id;
        cout << "\nEnter Book ID to return: ";
        cin >> id;

        int index = findBookIndex(id);
        if (index != -1) {
            if (!inventory[index].getIssueStatus()) {
                cout << "\n[Warning] This book was not issued.\n";
            } else {
                inventory[index].setIssueStatus(false);
                cout << "\n[Success] Book returned successfully!\n";
            }
        } else {
            cout << "\n[Error] Book not found.\n";
        }
    }
};

// Main function to run the CLI menu
int main() {
    Library lib;
    int choice;

    while (true) {
        cout << "\n"
             << "=============================\n"
             << "  Library Management System  \n"
             << "=============================\n"
             << "1. Add New Book\n"
             << "2. Display All Books\n"
             << "3. Search Book by ID\n"
             << "4. Issue a Book\n"
             << "5. Return a Book\n"
             << "6. Exit\n"
             << "=============================\n"
             << "Enter your choice (1-6): ";
        
        cin >> choice;

        // Handle invalid non-integer inputs gracefully
        if (cin.fail()) {
            cin.clear(); // clear error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
            cout << "\n[Error] Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                lib.addBook();
                break;
            case 2:
                lib.displayBooks();
                break;
            case 3:
                lib.searchBook();
                break;
            case 4:
                lib.issueBook();
                break;
            case 5:
                lib.returnBook();
                break;
            case 6:
                cout << "\nExiting the system. Goodbye!\n";
                return 0;
            default:
                cout << "\n[Error] Invalid choice. Please select from 1-6.\n";
        }
    }
    return 0;
}