#include <iostream>
#include <limits>
#include "LibraryManager.h"

using namespace std;

// --- Helper Functions ---
string input(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin >> ws, value); 
    return value;
}

int inputInt(const string& prompt) {
    cout << prompt;
    int value;
    while (!(cin >> value)) {
        cout << "Invalid input. Try again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return value;
}

// --- Sub-Menus ---
void menuBooks(LibraryManager& lm) {
    int c;
    do {
        cout << "\n[ BOOK MANAGER ]\n1. Add  2. Edit  3. Delete  4. Search  5. List  0. Back\nChoice: ";
        cin >> c;
        switch (c) {
            case 1: lm.addBook(input("Title: "), input("Author: ")); break;
            case 2: lm.editBook(inputInt("ID to Edit: "), input("New Title: "), input("New Author: ")); break;
            case 3: lm.deleteBook(inputInt("ID to Delete: ")); break;
            case 4: {
                auto res = lm.searchBook(input("Search (Title/Author): "));
                if(res.empty()) cout << "No books found.\n";
                else for(auto* b : res) cout << b->getId() << " | " << b->getName() << " | " << b->getStatus() << "\n";
                break;
            }
            case 5: lm.displayBooks(); break;
        }
    } while (c != 0);
}

void menuMembers(LibraryManager& lm) {
    int c;
    do {
        cout << "\n[ MEMBER MANAGER ]\n1. Add  2. Edit  3. Delete  4. Search  5. List  0. Back\nChoice: ";
        cin >> c;
        switch (c) {
            case 1: lm.addMember(input("Name: "), input("Address: "), input("Phone: ")); break;
            case 2: lm.editMember(inputInt("ID to Edit: "), input("New Name: "), input("New Addr: "), input("New Phone: ")); break;
            case 3: lm.deleteMember(inputInt("ID to Delete: ")); break;
            case 4: {
                auto res = lm.searchMember(input("Search Name: "));
                if(res.empty()) cout << "No members found.\n";
                else for(auto* m : res) cout << m->getId() << " | " << m->getName() << " | " << m->getPhone() << "\n";
                break;
            }
            case 5: lm.displayMembers(); break;
        }
    } while (c != 0);
}

void menuBorrowings(LibraryManager& lm) {
    int c;
    do {
        cout << "\n[ BORROWING MANAGER ]\n1. Borrow  2. Return  3. List  0. Back\nChoice: ";
        cin >> c;
        switch (c) {
            case 1: lm.borrowBook(inputInt("Book ID: "), inputInt("Member ID: "), input("Date (YYYY-MM-DD): ")); break;
            case 2: lm.returnBook(inputInt("Borrowing Index: "), input("Return Date (YYYY-MM-DD): ")); break;
            case 3: lm.displayBorrowings(); break;
        }
    } while (c != 0);
}

// --- Main Program ---
int main() {
    LibraryManager lm;
    lm.loadData(); 

    int choice;
    do {
        cout << "\n=== LIBRARY SYSTEM ===\n";
        cout << "1. Manage Books\n2. Manage Members\n3. Manage Borrowings\n4. Save & Exit\n";
        choice = inputInt("Enter choice: ");

        switch (choice) {
            case 1: menuBooks(lm); break;
            case 2: menuMembers(lm); break;
            case 3: menuBorrowings(lm); break;
            case 4: lm.saveData(); cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 4);

    return 0;
}