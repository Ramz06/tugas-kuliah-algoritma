#ifndef LIBRARY_MANAGER_H
#define LIBRARY_MANAGER_H

#include <vector>
#include <string>
#include "LibraryData.h" // Cukup include satu file ini

class LibraryManager {
private:
    std::vector<Book> books;
    std::vector<Member> members;
    std::vector<Borrowing> borrowings;

    int nextBookId;
    int nextMemberId;

    // Helper: Kalkulasi tanggal sederhana
    std::string addDays(const std::string& date, int days) const;

public:
    LibraryManager();
    ~LibraryManager();

    // --- Book Management ---
    void addBook(const std::string& title, const std::string& author);
    void editBook(int id, const std::string& title, const std::string& author);
    void deleteBook(int id);
    std::vector<Book*> searchBook(const std::string& query);
    void displayBooks() const;

    // --- Member Management ---
    void addMember(const std::string& name, const std::string& addr, const std::string& phone);
    void editMember(int id, const std::string& name, const std::string& addr, const std::string& phone);
    void deleteMember(int id);
    std::vector<Member*> searchMember(const std::string& query);
    void displayMembers() const;

    // --- Borrowing Management ---
    bool borrowBook(int bookId, int memberId, const std::string& date);
    bool returnBook(int borrowingIndex, const std::string& retDate);
    void displayBorrowings() const;

    // --- File Persistence ---
    void loadData();
    void saveData() const;
};

#endif // LIBRARY_MANAGER_H