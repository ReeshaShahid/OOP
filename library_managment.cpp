/*  ============================================================
    Library Management System  -  OOP CSC 152
    Concepts: Inheritance, Function Hiding, Composition,
              Friend Function, this pointer
  
    ============================================================ */

#include <iostream>
#include <vector>
#include <string>
using namespace std;


class Library;
class LibraryMember;
void adminView(const Library&, const vector<LibraryMember>&);

// =============================================================
//  BASE CLASS: LibraryResource
// =============================================================
class LibraryResource {
private:
    int    resourceID;
    string title;
    string author;
    bool   isAvailable;

  
    friend void adminView(const Library&, const vector<LibraryMember>&);

public:

    LibraryResource(int id = 0, const string& t = "", const string& a = "", bool avail = true)
        : resourceID(id), title(t), author(a), isAvailable(avail) {
    }

    // ── Getters ──────────────────────────────────────────────
    int    getResourceID()  const { return resourceID; }
    string getTitle()       const { return title; }
    string getAuthor()      const { return author; }
    bool   getIsAvailable() const { return isAvailable; }

    // ── Setters ──────────────────────────────────────────────

    void setResourceID(int resourceID) {
        this->resourceID = resourceID; 
    }

    void setTitle(const string& title) {
        this->title = title; 
    }

    void setAuthor(const string& author) {
        this->author = author;
    }

    void setIsAvailable(bool isAvailable) {
        this->isAvailable = isAvailable;
    }

    LibraryResource& setDetails(int id, const string& t, const string& a) {
        this->resourceID = id;
        this->title = t;
        this->author = a;
        return *this; 
    }

    
    void displayDetails() const {
        cout << "  ID      : " << resourceID << "\n"
            << "  Title   : " << title << "\n"
            << "  Author  : " << author << "\n"
            << "  Status  : " << (isAvailable ? "Available" : "Borrowed") << "\n";
    }

    double calculateLateFee(int daysLate) const {
        return daysLate * 1.0;
    }

    ~LibraryResource() {}
};

// =============================================================
//  DERIVED CLASS: Book
//  Inherits from LibraryResource using public inheritance
// =============================================================
class Book : public LibraryResource {
private:
    string ISBN;
    int    pageCount;

public:
    Book(int id, const string& t, const string& a, const string& isbn, int pages)
        : LibraryResource(id, t, a, true), ISBN(isbn), pageCount(pages) {
    }
    double calculateLateFee(int daysLate) const {
        return daysLate * 5.0; // Book rate: Rs. 5 per day
    }

    void displayDetails() const {
        cout << "  [BOOK]\n";
        LibraryResource::displayDetails(); 
        cout << "  ISBN    : " << ISBN << "\n"
            << "  Pages   : " << pageCount << "\n";
    }
};

// =============================================================
//  DERIVED CLASS: Magazine
//  Inherits from LibraryResource using public inheritance
// =============================================================
class Magazine : public LibraryResource {
private:
    int issueNumber;

public:
    Magazine(int id, const string& t, const string& a, int issue)
        : LibraryResource(id, t, a, true), issueNumber(issue) {
    }

    double calculateLateFee(int daysLate) const {
        return daysLate * 3.0;
    }


    void displayDetails() const {
        cout << "  [MAGAZINE]\n";
        LibraryResource::displayDetails();
        cout << "  Issue # : " << issueNumber << "\n";
    }
};

// =============================================================
//  DERIVED CLASS: DVD
//  Inherits from LibraryResource using public inheritance
// =============================================================
class DVD : public LibraryResource {
private:
    int duration; 

public:
    DVD(int id, const string& t, const string& a, int dur)
        : LibraryResource(id, t, a, true), duration(dur) {
    }

   
    double calculateLateFee(int daysLate) const {
        return daysLate * 10.0;
    }

 
    void displayDetails() const {
        cout << "  [DVD]\n";
        LibraryResource::displayDetails();
        cout << "  Duration: " << duration << " min\n";
    }
};

// =============================================================
//  LIBRARY CLASS
// =============================================================
class Library {
private:
    vector<Book>     books;
    vector<Magazine> magazines;
    vector<DVD>      dvds;

    friend void adminView(const Library&, const vector<LibraryMember>&);

public:

    void addBook(const Book& b) { books.push_back(b); }
    void addMagazine(const Magazine& m) { magazines.push_back(m); }
    void addDVD(const DVD& d) { dvds.push_back(d); }

 
    bool resourceExists(int resID) const {
        for (int i = 0; i < (int)books.size(); i++)
            if (books[i].getResourceID() == resID) return true;
        for (int i = 0; i < (int)magazines.size(); i++)
            if (magazines[i].getResourceID() == resID) return true;
        for (int i = 0; i < (int)dvds.size(); i++)
            if (dvds[i].getResourceID() == resID) return true;
        return false;
    }


    Book* findBook(int resID) {
        for (int i = 0; i < (int)books.size(); i++)
            if (books[i].getResourceID() == resID) return &books[i];
        return nullptr;
    }

    Magazine* findMagazine(int resID) {
        for (int i = 0; i < (int)magazines.size(); i++)
            if (magazines[i].getResourceID() == resID) return &magazines[i];
        return nullptr;
    }

    DVD* findDVD(int resID) {
        for (int i = 0; i < (int)dvds.size(); i++)
            if (dvds[i].getResourceID() == resID) return &dvds[i];
        return nullptr;
    }


    int getResourceType(int resID) const {
        for (int i = 0; i < (int)books.size(); i++)
            if (books[i].getResourceID() == resID) return 1;
        for (int i = 0; i < (int)magazines.size(); i++)
            if (magazines[i].getResourceID() == resID) return 2;
        for (int i = 0; i < (int)dvds.size(); i++)
            if (dvds[i].getResourceID() == resID) return 3;
        return 0;
    }

    bool isAvailable(int resID) const {
        for (int i = 0; i < (int)books.size(); i++)
            if (books[i].getResourceID() == resID) return books[i].getIsAvailable();
        for (int i = 0; i < (int)magazines.size(); i++)
            if (magazines[i].getResourceID() == resID) return magazines[i].getIsAvailable();
        for (int i = 0; i < (int)dvds.size(); i++)
            if (dvds[i].getResourceID() == resID) return dvds[i].getIsAvailable();
        return false;
    }

   
    void displayAllResources() const {
        bool empty = books.empty() && magazines.empty() && dvds.empty();
        if (empty) { cout << "  No resources in library.\n"; return; }

        for (int i = 0; i < (int)books.size(); i++) {
            books[i].displayDetails(); 
            cout << "  ---\n";
        }
        for (int i = 0; i < (int)magazines.size(); i++) {
            magazines[i].displayDetails(); 
            cout << "  ---\n";
        }
        for (int i = 0; i < (int)dvds.size(); i++) {
            dvds[i].displayDetails(); 
            cout << "  ---\n";
        }
    }

   
    ~Library() {}
};

// =============================================================
class LibraryMember {
private:
    int    memberID;
    string name;

    vector<Book>     borrowedBooks;
    vector<Magazine> borrowedMagazines;
    vector<DVD>      borrowedDVDs;

   
    friend void adminView(const Library&, const vector<LibraryMember>&);

public:
    LibraryMember(int id, const string& n) : memberID(id), name(n) {}

    int    getMemberID() const { return memberID; }
    string getName()     const { return name; }

    void borrowBook(Book& b) {
        b.setIsAvailable(false);
        borrowedBooks.push_back(b); 
    }

    void borrowMagazine(Magazine& m) {
        m.setIsAvailable(false);
        borrowedMagazines.push_back(m);
    }

    void borrowDVD(DVD& d) {
        d.setIsAvailable(false);
        borrowedDVDs.push_back(d);
    }

    // ── Return  ─────────────────────────────────────────
    bool returnResource(int resID) {
        for (int i = 0; i < (int)borrowedBooks.size(); i++) {
            if (borrowedBooks[i].getResourceID() == resID) {
                borrowedBooks.erase(borrowedBooks.begin() + i);
                return true;
            }
        }
        for (int i = 0; i < (int)borrowedMagazines.size(); i++) {
            if (borrowedMagazines[i].getResourceID() == resID) {
                borrowedMagazines.erase(borrowedMagazines.begin() + i);
                return true;
            }
        }
        for (int i = 0; i < (int)borrowedDVDs.size(); i++) {
            if (borrowedDVDs[i].getResourceID() == resID) {
                borrowedDVDs.erase(borrowedDVDs.begin() + i);
                return true;
            }
        }
        return false;
    }

    bool hasBorrowed(int resID) const {
        for (int i = 0; i < (int)borrowedBooks.size(); i++)
            if (borrowedBooks[i].getResourceID() == resID) return true;
        for (int i = 0; i < (int)borrowedMagazines.size(); i++)
            if (borrowedMagazines[i].getResourceID() == resID) return true;
        for (int i = 0; i < (int)borrowedDVDs.size(); i++)
            if (borrowedDVDs[i].getResourceID() == resID) return true;
        return false;
    }

    int getBorrowedType(int resID) const {
        for (int i = 0; i < (int)borrowedBooks.size(); i++)
            if (borrowedBooks[i].getResourceID() == resID) return 1;
        for (int i = 0; i < (int)borrowedMagazines.size(); i++)
            if (borrowedMagazines[i].getResourceID() == resID) return 2;
        for (int i = 0; i < (int)borrowedDVDs.size(); i++)
            if (borrowedDVDs[i].getResourceID() == resID) return 3;
        return 0;
    }

  
    void displayBorrowedItems() const {
        bool empty = borrowedBooks.empty() && borrowedMagazines.empty() && borrowedDVDs.empty();
        if (empty) { cout << "  (no borrowed items)\n"; return; }

        for (int i = 0; i < (int)borrowedBooks.size(); i++) {
            borrowedBooks[i].displayDetails(); 
            cout << "  ---\n";
        }
        for (int i = 0; i < (int)borrowedMagazines.size(); i++) {
            borrowedMagazines[i].displayDetails(); // Magazine::displayDetails()
            cout << "  ---\n";
        }
        for (int i = 0; i < (int)borrowedDVDs.size(); i++) {
            borrowedDVDs[i].displayDetails(); // DVD::displayDetails()
            cout << "  ---\n";
        }
    }

    double calculateTotalLateFee(int daysLate) const {
        double total = 0;
        for (int i = 0; i < (int)borrowedBooks.size(); i++)
            total += borrowedBooks[i].calculateLateFee(daysLate);     // Book: Rs. 5/day
        for (int i = 0; i < (int)borrowedMagazines.size(); i++)
            total += borrowedMagazines[i].calculateLateFee(daysLate); // Magazine: Rs. 3/day
        for (int i = 0; i < (int)borrowedDVDs.size(); i++)
            total += borrowedDVDs[i].calculateLateFee(daysLate);      // DVD: Rs. 10/day
        return total;
    }

    ~LibraryMember() {}
};

void adminView(const Library& lib, const vector<LibraryMember>& members) {
    cout << "\n=========== ADMIN VIEW ===========\n";

    cout << "\n--- All Library Resources ---\n";
    bool libEmpty = lib.books.empty() && lib.magazines.empty() && lib.dvds.empty();
    if (libEmpty) {
        cout << "  No resources.\n";
    }
    else {
      
        for (int i = 0; i < (int)lib.books.size(); i++) {
            cout << "  [BOOK] ID: " << lib.books[i].resourceID
                << " | Title: " << lib.books[i].title
                << " | Available: " << (lib.books[i].isAvailable ? "Yes" : "No") << "\n";
        }
        // Magazines
        for (int i = 0; i < (int)lib.magazines.size(); i++) {
            cout << "  [MAGAZINE] ID: " << lib.magazines[i].resourceID
                << " | Title: " << lib.magazines[i].title
                << " | Available: " << (lib.magazines[i].isAvailable ? "Yes" : "No") << "\n";
        }
        // DVDs
        for (int i = 0; i < (int)lib.dvds.size(); i++) {
            cout << "  [DVD] ID: " << lib.dvds[i].resourceID
                << " | Title: " << lib.dvds[i].title
                << " | Available: " << (lib.dvds[i].isAvailable ? "Yes" : "No") << "\n";
        }
    }

    cout << "\n--- All Registered Members ---\n";
    if (members.empty()) {
        cout << "  No members.\n";
    }
    else {
        for (int i = 0; i < (int)members.size(); i++) {
           
            cout << "  Member ID: " << members[i].memberID
                << " | Name: " << members[i].name << "\n";

            bool noItems = members[i].borrowedBooks.empty()
                && members[i].borrowedMagazines.empty()
                && members[i].borrowedDVDs.empty();
            if (noItems) {
                cout << "    Borrowed: (none)\n";
            }
            else {
                cout << "    Borrowed:\n";
             
                for (int j = 0; j < (int)members[i].borrowedBooks.size(); j++)
                    cout << "      - [Book "
                    << members[i].borrowedBooks[j].resourceID << "] "
                    << members[i].borrowedBooks[j].title << "\n";
                for (int j = 0; j < (int)members[i].borrowedMagazines.size(); j++)
                    cout << "      - [Magazine "
                    << members[i].borrowedMagazines[j].resourceID << "] "
                    << members[i].borrowedMagazines[j].title << "\n";
                for (int j = 0; j < (int)members[i].borrowedDVDs.size(); j++)
                    cout << "      - [DVD "
                    << members[i].borrowedDVDs[j].resourceID << "] "
                    << members[i].borrowedDVDs[j].title << "\n";
            }
        }
    }
    cout << "===================================\n";
}

// =============================================================
//  MENU PRINT
// =============================================================
void printMenu() {
    cout << "\n===== Library Management System =====\n"
        << " 1. Add a new Resource\n"
        << " 2. Register a new Member\n"
        << " 3. Borrow a Resource\n"
        << " 4. Return a Resource\n"
        << " 5. Display all Resources\n"
        << " 6. Display Member's Borrowed Items\n"
        << " 7. Calculate Late Fee\n"
        << " 8. Admin View\n"
        << " 9. Exit\n"
        << "Enter choice: ";
}

// =============================================================
//  MAIN
// =============================================================
int main() {
    Library lib;
    vector<LibraryMember> members;
    int choice;

    do {
        printMenu();
        cin >> choice;

        // ── 1. Add Resource ──────────────────────────────────
        if (choice == 1) {
            int type;
            cout << "Resource type  1=Book  2=Magazine  3=DVD : ";
            cin >> type;

            int id; string title, author;
            cout << "Resource ID: "; cin >> id;
            cin.ignore();
            cout << "Title      : "; getline(cin, title);
            cout << "Author     : "; getline(cin, author);

            if (lib.resourceExists(id)) {
                cout << "Error: Resource ID already exists.\n";
            }
            else if (type == 1) {
                string isbn; int pages;
                cout << "ISBN       : "; cin >> isbn;
                cout << "Page count : "; cin >> pages;
                lib.addBook(Book(id, title, author, isbn, pages));
                cout << "Book added successfully.\n";
            }
            else if (type == 2) {
                int issue;
                cout << "Issue number: "; cin >> issue;
                lib.addMagazine(Magazine(id, title, author, issue));
                cout << "Magazine added successfully.\n";
            }
            else if (type == 3) {
                int dur;
                cout << "Duration (min): "; cin >> dur;
                lib.addDVD(DVD(id, title, author, dur));
                cout << "DVD added successfully.\n";
            }
            else {
                cout << "Invalid resource type.\n";
            }
        }

        // ── 2. Register Member ───────────────────────────────
        else if (choice == 2) {
            int id; string name;
            cout << "Member ID  : "; cin >> id;
            cin.ignore();
            cout << "Member Name: "; getline(cin, name);

            bool exists = false;
            for (int i = 0; i < (int)members.size(); i++)
                if (members[i].getMemberID() == id) { exists = true; break; }

            if (exists)
                cout << "Error: Member ID already exists.\n";
            else {
                members.push_back(LibraryMember(id, name));
                cout << "Member registered successfully.\n";
            }
        }

        // ── 3. Borrow Resource ───────────────────────────────
        else if (choice == 3) {
            int mID, rID;
            cout << "Member ID  : "; cin >> mID;
            cout << "Resource ID: "; cin >> rID;

            LibraryMember* mem = nullptr;
            for (int i = 0; i < (int)members.size(); i++)
                if (members[i].getMemberID() == mID) { mem = &members[i]; break; }

            if (!mem) {
                cout << "Error: Member not found.\n";
            }
            else if (!lib.resourceExists(rID)) {
                cout << "Error: Resource not found.\n";
            }
            else if (!lib.isAvailable(rID)) {
                cout << "Error: Resource already borrowed.\n";
            }
            else {
                int rType = lib.getResourceType(rID);
                if (rType == 1) {
                    Book* b = lib.findBook(rID);
                    mem->borrowBook(*b);
                    b->setIsAvailable(false); 
                }
                else if (rType == 2) {
                    Magazine* m = lib.findMagazine(rID);
                    mem->borrowMagazine(*m);
                    m->setIsAvailable(false);
                }
                else if (rType == 3) {
                    DVD* d = lib.findDVD(rID);
                    mem->borrowDVD(*d);
                    d->setIsAvailable(false);
                }
                cout << "Resource borrowed successfully.\n";
            }
        }

        // ── 4. Return Resource ───────────────────────────────
        else if (choice == 4) {
            int mID, rID;
            cout << "Member ID  : "; cin >> mID;
            cout << "Resource ID: "; cin >> rID;

            LibraryMember* mem = nullptr;
            for (int i = 0; i < (int)members.size(); i++)
                if (members[i].getMemberID() == mID) { mem = &members[i]; break; }

            if (!mem) {
                cout << "Error: Member not found.\n";
            }
            else if (!lib.resourceExists(rID)) {
                cout << "Error: Resource not found.\n";
            }
            else if (!mem->hasBorrowed(rID)) {
                cout << "Error: This member has not borrowed that resource.\n";
            }
            else {
                mem->returnResource(rID); 
                int rType = lib.getResourceType(rID);
                if (rType == 1) lib.findBook(rID)->setIsAvailable(true);
                else if (rType == 2) lib.findMagazine(rID)->setIsAvailable(true);
                else if (rType == 3) lib.findDVD(rID)->setIsAvailable(true);
                cout << "Resource returned successfully.\n";
            }
        }

        // ── 5. Display All Resources ─────────────────────────
        else if (choice == 5) {
            cout << "\n--- All Resources ---\n";
            lib.displayAllResources();
        }

        // ── 6. Display Member's Borrowed Items ───────────────
        else if (choice == 6) {
            int mID; cout << "Member ID: "; cin >> mID;
            LibraryMember* mem = nullptr;
            for (int i = 0; i < (int)members.size(); i++)
                if (members[i].getMemberID() == mID) { mem = &members[i]; break; }

            if (!mem)
                cout << "Error: Member not found.\n";
            else {
                cout << "\nBorrowed items for " << mem->getName() << ":\n";
                mem->displayBorrowedItems();
            }
        }

        // ── 7. Calculate Late Fee ────────────────────────────
        else if (choice == 7) {
            int mID, days;
            cout << "Member ID : "; cin >> mID;
            cout << "Days late : "; cin >> days;

            LibraryMember* mem = nullptr;
            for (int i = 0; i < (int)members.size(); i++)
                if (members[i].getMemberID() == mID) { mem = &members[i]; break; }

            if (!mem)
                cout << "Error: Member not found.\n";
            else
                cout << "Total late fee for " << mem->getName()
                << " (" << days << " days late): Rs. "
                << mem->calculateTotalLateFee(days) << "\n";
        }

        // ── 8. Admin View ────────────────────────────────────
        else if (choice == 8) {
            adminView(lib, members); // friend function call
        }

        // ── 9. Exit ──────────────────────────────────────────
        else if (choice == 9) {
            cout << "Exiting. Goodbye!\n";
        }
        else {
            cout << "Invalid choice. Please enter 1-9.\n";
        }

    } while (choice != 9);

    return 0;
}