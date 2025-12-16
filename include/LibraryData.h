#ifndef LIBRARY_DATA_H
#define LIBRARY_DATA_H

#include <string>
#include <sstream>

// =====================
// 1. ENTITY (Base Class)
// =====================
class Entity {
protected:
    int id;
    std::string name;

public:
    Entity() : id(0), name("") {}
    Entity(int id, const std::string& name) : id(id), name(name) {}
    virtual ~Entity() {} // Virtual destructor is crucial

    int getId() const { return id; }
    std::string getName() const { return name; }
    void setName(const std::string& name) { this->name = name; }
};

// =====================
// 2. BOOK
// =====================
class Book : public Entity {
private:
    std::string author;
    std::string status;  // "available", "borrowed", "deleted"
    bool isDeleted;

public:
    Book() : Entity(), author(""), status("available"), isDeleted(false) {}
    Book(int id, const std::string& title, const std::string& author) 
        : Entity(id, title), author(author), status("available"), isDeleted(false) {}

    std::string getAuthor() const { return author; }
    std::string getStatus() const { return status; }
    bool getIsDeleted() const { return isDeleted; }

    void setAuthor(const std::string& author) { this->author = author; }
    void setStatus(const std::string& status) { this->status = status; }
    void setIsDeleted(bool deleted) { this->isDeleted = deleted; }

    void updateStatus(const std::string& newStatus) {
        if (!isDeleted) setStatus(newStatus);
    }
};

// =====================
// 3. MEMBER
// =====================
class Member : public Entity {
private:
    std::string address;
    std::string phone;

public:
    Member() : Entity(), address(""), phone("") {}
    Member(int id, const std::string& name, const std::string& addr, const std::string& phone) 
        : Entity(id, name), address(addr), phone(phone) {}

    std::string getAddress() const { return address; }
    std::string getPhone() const { return phone; }
    void setAddress(const std::string& addr) { this->address = addr; }
    void setPhone(const std::string& phone) { this->phone = phone; }
};

// =====================
// 4. BORROWING
// =====================
class Borrowing {
private:
    int bookId;
    int memberId;
    std::string borrowDate;
    std::string dueDate;
    std::string returnDate;

    // Helper: Hitung selisih hari
    int daysBetween(const std::string& start, const std::string& end) const {
        int y1, m1, d1, y2, m2, d2; char dash;
        std::stringstream(start) >> y1 >> dash >> m1 >> dash >> d1;
        std::stringstream(end)   >> y2 >> dash >> m2 >> dash >> d2;
        return (y2 - y1) * 365 + (m2 - m1) * 30 + (d2 - d1);
    }

public:
    Borrowing() : bookId(0), memberId(0) {}
    Borrowing(int bId, int mId, const std::string& bDate, const std::string& dDate) 
        : bookId(bId), memberId(mId), borrowDate(bDate), dueDate(dDate) {}

    int getBookId() const { return bookId; }
    int getMemberId() const { return memberId; }
    std::string getBorrowDate() const { return borrowDate; }
    std::string getDueDate() const { return dueDate; }
    std::string getReturnDate() const { return returnDate; }
    
    void setReturnDate(const std::string& rDate) { returnDate = rDate; }

    double calculateFine() const {
        if (returnDate.empty()) return 0.0;
        int overdue = daysBetween(dueDate, returnDate);
        return (overdue > 0) ? overdue * 1.0 : 0.0;
    }
};

#endif // LIBRARY_DATA_H