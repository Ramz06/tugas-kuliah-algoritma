#include "LibraryManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cstdlib> // Tambahan untuk getenv

using namespace std;

// ... (Constructor, Destructor, dan Helper addDays TETAP SAMA seperti sebelumnya) ...
// ... (Bagian Book Management, Member Management, Borrowing Management TETAP SAMA) ...

// Constructor
LibraryManager::LibraryManager() : nextBookId(1), nextMemberId(1) {}
LibraryManager::~LibraryManager() {}

// --- Helpers ---
string LibraryManager::addDays(const string& date, int days) const {
    int y, m, d; char dash;
    istringstream ss(date);
    ss >> y >> dash >> m >> dash >> d;
    d += days; 
    while (d > 30) { d -= 30; m++; if(m > 12) { m=1; y++; } }
    ostringstream oss;
    oss << y << "-" << setw(2) << setfill('0') << m << "-" << setw(2) << setfill('0') << d;
    return oss.str();
}

// --- Book Management ---
void LibraryManager::addBook(const string& title, const string& author) {
    books.emplace_back(nextBookId++, title, author);
    cout << "[INFO] Book added. ID: " << (nextBookId - 1) << "\n";
}

void LibraryManager::editBook(int id, const string& title, const string& author) {
    for (auto& b : books) {
        if (b.getId() == id) {
            b.setName(title); b.setAuthor(author);
            cout << "[INFO] Book updated.\n"; return;
        }
    }
    cout << "[ERR] Book ID not found.\n";
}

void LibraryManager::deleteBook(int id) {
    for (auto& b : books) {
        if (b.getId() == id) {
            b.setIsDeleted(true); b.setStatus("deleted");
            cout << "[INFO] Book deleted.\n"; return;
        }
    }
    cout << "[ERR] Book ID not found.\n";
}

vector<Book*> LibraryManager::searchBook(const string& query) {
    vector<Book*> res;
    for (auto& b : books) {
        if (!b.getIsDeleted() && (b.getName() == query || b.getAuthor() == query)) 
            res.push_back(&b);
    }
    return res;
}

void LibraryManager::displayBooks() const {
    cout << "\n--- Books ---\n";
    for (const auto& b : books) {
        if (!b.getIsDeleted())
            cout << b.getId() << " | " << b.getName() << " | " << b.getAuthor() << " | " << b.getStatus() << "\n";
    }
}

// --- Member Management ---
void LibraryManager::addMember(const string& name, const string& addr, const string& phone) {
    members.emplace_back(nextMemberId++, name, addr, phone);
    cout << "[INFO] Member added. ID: " << (nextMemberId - 1) << "\n";
}

void LibraryManager::editMember(int id, const string& name, const string& addr, const string& phone) {
    for (auto& m : members) {
        if (m.getId() == id) {
            m.setName(name); m.setAddress(addr); m.setPhone(phone);
            cout << "[INFO] Member updated.\n"; return;
        }
    }
    cout << "[ERR] Member ID not found.\n";
}

void LibraryManager::deleteMember(int id) {
    auto it = remove_if(members.begin(), members.end(), [id](Member& m){ return m.getId() == id; });
    if (it != members.end()) {
        members.erase(it, members.end());
        cout << "[INFO] Member deleted.\n";
    } else {
        cout << "[ERR] Member ID not found.\n";
    }
}

vector<Member*> LibraryManager::searchMember(const string& query) {
    vector<Member*> res;
    for (auto& m : members) { if (m.getName() == query) res.push_back(&m); }
    return res;
}

void LibraryManager::displayMembers() const {
    cout << "\n--- Members ---\n";
    for (const auto& m : members)
        cout << m.getId() << " | " << m.getName() << " | " << m.getAddress() << " | " << m.getPhone() << "\n";
}

// --- Borrowing Management ---
bool LibraryManager::borrowBook(int bookId, int memberId, const string& date) {
    Book* targetBook = nullptr;
    for (auto& b : books) {
        if (b.getId() == bookId && !b.getIsDeleted() && b.getStatus() == "available") {
            targetBook = &b; break;
        }
    }
    if (!targetBook) { cout << "[ERR] Book unavailable/not found.\n"; return false; }

    bool memberExists = false;
    for (const auto& m : members) { if (m.getId() == memberId) { memberExists = true; break; } }
    if (!memberExists) { cout << "[ERR] Member not found.\n"; return false; }

    targetBook->updateStatus("borrowed");
    string due = addDays(date, 7);
    borrowings.emplace_back(bookId, memberId, date, due);
    cout << "[INFO] Success. Due: " << due << "\n";
    return true;
}

bool LibraryManager::returnBook(int idx, const string& retDate) {
    if (idx < 0 || idx >= borrowings.size()) return false;
    Borrowing& b = borrowings[idx];
    b.setReturnDate(retDate);

    for (auto& book : books) {
        if (book.getId() == b.getBookId()) { book.updateStatus("available"); break; }
    }
    cout << "[INFO] Returned. Fine: $" << b.calculateFine() << "\n";
    return true;
}

void LibraryManager::displayBorrowings() const {
    cout << "\n--- Borrowings ---\n";
    for (size_t i = 0; i < borrowings.size(); ++i) {
        const auto& b = borrowings[i];
        cout << i << " | B_ID:" << b.getBookId() << " | M_ID:" << b.getMemberId()
             << " | Due:" << b.getDueDate() << " | Ret:" << (b.getReturnDate().empty()?"-":b.getReturnDate()) << "\n";
    }
}

// --- Helper untuk Mendapatkan Path Folder Save ---
string getSavePath() {
    const char* homeDir = getenv("HOME");
    if (!homeDir) return ""; // Fallback jika gagal
    return string(homeDir) + "/vscode/cpp/unpam/management_perpus_project/src/save/";
}

// --- File I/O ---
void LibraryManager::saveData() const {
    string path = getSavePath();
    ofstream fb(path + "books.txt"), fm(path + "members.txt"), fbr(path + "borrowings.txt");
    
    // Cek apakah file berhasil dibuka (opsional tapi bagus untuk debugging)
    if (!fb.is_open()) { cout << "[ERR] Cannot save to " << path << "\n"; return; }

    for (const auto& b : books) 
        fb << b.getId() << "\t" << b.getName() << "\t" << b.getAuthor() << "\t" << b.getStatus() << "\t" << b.getIsDeleted() << "\n";
    for (const auto& m : members) 
        fm << m.getId() << "\t" << m.getName() << "\t" << m.getAddress() << "\t" << m.getPhone() << "\n";
    for (const auto& b : borrowings) 
        fbr << b.getBookId() << "\t" << b.getMemberId() << "\t" << b.getBorrowDate() << "\t" << b.getDueDate() << "\t" << b.getReturnDate() << "\n";
        
    cout << "[INFO] All data saved to " << path << "\n";
}

void LibraryManager::loadData() {
    string path = getSavePath();
    ifstream fb(path + "books.txt"), fm(path + "members.txt"), fbr(path + "borrowings.txt");
    string line;
    
    if(fb.is_open()) {
        while(getline(fb, line)) {
            stringstream ss(line); 
            int id; string t, a, s, del;
            ss >> id; ss.ignore(); getline(ss, t, '\t'); getline(ss, a, '\t'); getline(ss, s, '\t'); ss >> del;
            Book b(id, t, a); b.setStatus(s); b.setIsDeleted(del == "1");
            books.push_back(b);
            if(id >= nextBookId) nextBookId = id + 1;
        }
    }
    if(fm.is_open()) {
        while(getline(fm, line)) {
            stringstream ss(line);
            int id; string n, ad, p;
            ss >> id; ss.ignore(); getline(ss, n, '\t'); getline(ss, ad, '\t'); getline(ss, p, '\t');
            members.emplace_back(id, n, ad, p);
            if(id >= nextMemberId) nextMemberId = id + 1;
        }
    }
    if(fbr.is_open()) {
        while(getline(fbr, line)) {
            stringstream ss(line);
            int bid, mid; string bd, dd, rd;
            ss >> bid >> mid; ss.ignore(); getline(ss, bd, '\t'); getline(ss, dd, '\t'); getline(ss, rd, '\t');
            Borrowing b(bid, mid, bd, dd); b.setReturnDate(rd);
            borrowings.push_back(b);
        }
    }
    cout << "[INFO] Data loaded from " << path << "\n";
}