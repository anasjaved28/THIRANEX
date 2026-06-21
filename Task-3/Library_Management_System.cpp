#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Book {
public:
    int bookID;
    string title;
    string author;
    bool isIssued;
    int issuedToMemberID;

    Book(int id, string t, string a)
    {
        bookID = id;
        title = t;
        author = a;
        isIssued = false;
        issuedToMemberID = -1;
    }
};

class Member {
public:
    int memberID;
    string name;

    Member(int id, string n)
    {
        memberID = id;
        name = n;
    }
};

class Library {
private:
    vector<Book> books;
    vector<Member> members;

    Book* findBook(int id)
    {
        for (auto& book : books) {
            if (book.bookID == id)
                return &book;
        }
        return nullptr;
    }

    Member* findMember(int id)
    {
        for (auto& member : members) {
            if (member.memberID == id)
                return &member;
        }
        return nullptr;
    }

public:
    void addBook()
    {
        int id;
        string title, author;

        cout << "\nEnter Book ID: ";
        cin >> id;
        cin.ignore();

        if (findBook(id) != nullptr) {
            cout << "Book ID already exists.\n";
            return;
        }

        cout << "Enter Title: ";
        getline(cin, title);

        cout << "Enter Author: ";
        getline(cin, author);

        books.push_back(Book(id, title, author));

        cout << "Book added successfully.\n";
    }

    void addMember()
    {
        int id;
        string name;

        cout << "\nEnter Member ID: ";
        cin >> id;
        cin.ignore();

        if (findMember(id) != nullptr) {
            cout << "Member ID already exists.\n";
            return;
        }

        cout << "Enter Member Name: ";
        getline(cin, name);

        members.push_back(Member(id, name));

        cout << "Member added successfully.\n";
    }

    void issueBook()
    {
        int bookID, memberID;

        cout << "\nEnter Book ID: ";
        cin >> bookID;

        Book* book = findBook(bookID);

        if (book == nullptr) {
            cout << "Book not found.\n";
            return;
        }

        if (book->isIssued) {
            cout << "Book is already issued.\n";
            return;
        }

        cout << "Enter Member ID: ";
        cin >> memberID;

        Member* member = findMember(memberID);

        if (member == nullptr) {
            cout << "Member not found.\n";
            return;
        }

        book->isIssued = true;
        book->issuedToMemberID = memberID;

        cout << "Book issued successfully to "
             << member->name << ".\n";
    }

    void returnBook()
    {
        int bookID;

        cout << "\nEnter Book ID to return: ";
        cin >> bookID;

        Book* book = findBook(bookID);

        if (book == nullptr) {
            cout << "Book not found.\n";
            return;
        }

        if (!book->isIssued) {
            cout << "Book is not currently issued.\n";
            return;
        }

        book->isIssued = false;
        book->issuedToMemberID = -1;

        cout << "Book returned successfully.\n";
    }

    void searchByTitle()
    {
        string searchTitle;
        bool found = false;

        cin.ignore();

        cout << "\nEnter Title: ";
        getline(cin, searchTitle);

        cout << "\nSearch Results:\n";

        for (const auto& book : books) {
            if (book.title.find(searchTitle) != string::npos) {
                displayBook(book);
                found = true;
            }
        }

        if (!found)
            cout << "No matching books found.\n";
    }

    void searchByAuthor()
    {
        string searchAuthor;
        bool found = false;

        cin.ignore();

        cout << "\nEnter Author: ";
        getline(cin, searchAuthor);

        cout << "\nSearch Results:\n";

        for (const auto& book : books) {
            if (book.author.find(searchAuthor) != string::npos) {
                displayBook(book);
                found = true;
            }
        }

        if (!found)
            cout << "No matching books found.\n";
    }

    void displayBook(const Book& book)
    {
        cout << "\nBook ID: " << book.bookID;
        cout << "\nTitle: " << book.title;
        cout << "\nAuthor: " << book.author;

        if (book.isIssued)
            cout << "\nStatus: Issued to Member ID "
                 << book.issuedToMemberID;
        else
            cout << "\nStatus: Available";

        cout << "\n---------------------------\n";
    }

    void displayAllBooks()
    {
        if (books.empty()) {
            cout << "\nNo books available.\n";
            return;
        }

        cout << "\n===== BOOK LIST =====\n";

        for (const auto& book : books)
            displayBook(book);
    }

    void displayAllMembers()
    {
        if (members.empty()) {
            cout << "\nNo members available.\n";
            return;
        }

        cout << "\n===== MEMBER LIST =====\n";

        for (const auto& member : members) {
            cout << "Member ID: " << member.memberID
                 << "\nName: " << member.name
                 << "\n---------------------------\n";
        }
    }

    void displayBorrowingRecords()
    {
        bool found = false;

        cout << "\n===== BORROWING RECORDS =====\n";

        for (const auto& book : books) {
            if (book.isIssued) {
                cout << "Book ID: " << book.bookID
                     << " | Title: " << book.title
                     << " | Borrowed By Member ID: "
                     << book.issuedToMemberID << "\n";

                found = true;
            }
        }

        if (!found)
            cout << "No active borrowing records.\n";
    }
};

int main()
{
    Library library;
    int choice;

    do {
        cout << "\n==================================";
        cout << "\n      LIBRARY MANAGEMENT SYSTEM";
        cout << "\n==================================";
        cout << "\n1. Add Book";
        cout << "\n2. Add Member";
        cout << "\n3. Issue Book";
        cout << "\n4. Return Book";
        cout << "\n5. Search Book by Title";
        cout << "\n6. Search Book by Author";
        cout << "\n7. Display All Books";
        cout << "\n8. Display All Members";
        cout << "\n9. Display Borrowing Records";
        cout << "\n10. Exit";
        cout << "\n\nEnter Choice: ";

        cin >> choice;

        switch (choice) {
        case 1:
            library.addBook();
            break;

        case 2:
            library.addMember();
            break;

        case 3:
            library.issueBook();
            break;

        case 4:
            library.returnBook();
            break;

        case 5:
            library.searchByTitle();
            break;

        case 6:
            library.searchByAuthor();
            break;

        case 7:
            library.displayAllBooks();
            break;

        case 8:
            library.displayAllMembers();
            break;

        case 9:
            library.displayBorrowingRecords();
            break;

        case 10:
            cout << "\nExiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice.\n";
        }

    } while (choice != 10);

    return 0;
}