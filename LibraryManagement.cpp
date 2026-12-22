
#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>
#include <limits>
using namespace std;

// Structure for Book Details
struct Book {
    int id;
    char title[100];
    char author[100];
    int totalCopies;
    int availableCopies;
};

// Structure for Member Details
struct Member {
    int id;
    char name[100];
};

// Structure for Issue Records
struct Issue {
    int bookId;
    int memberId;
    bool active;
};

// Function to check whether a book exists
bool bookExists(int id) {
    ifstream file("books.dat", ios::binary);
    Book b;

    while (file.read((char*)&b, sizeof(b))) {
        if (b.id == id) {
            return true;
        }
    }

    return false;
}

// Function to check whether a member exists
bool memberExists(int id) {
    ifstream file("members.dat", ios::binary);
    Member m;

    while (file.read((char*)&m, sizeof(m))) {
        if (m.id == id) {
            return true;
        }
    }

    return false;
}

// Function to add a new book
void addBook() {
    Book b;

    cout << "\nEnter Book ID: ";
    cin >> b.id;

    if (bookExists(b.id)) {
        cout << "Book ID already exists!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Book Title: ";
    cin.getline(b.title, 100);

    cout << "Enter Author Name: ";
    cin.getline(b.author, 100);

    cout << "Enter Number of Copies: ";
    cin >> b.totalCopies;

    if (b.totalCopies <= 0) {
        cout << "Invalid number of copies!\n";
        return;
    }

    b.availableCopies = b.totalCopies;

    ofstream file("books.dat", ios::binary | ios::app);
    file.write((char*)&b, sizeof(b));
    file.close();

    cout << "\nBook Added Successfully!\n";
}

// Function to register a member
void addMember() {
    Member m;

    cout << "\nEnter Member ID: ";
    cin >> m.id;

    if (memberExists(m.id)) {
        cout << "Member ID already exists!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Member Name: ";
    cin.getline(m.name, 100);

    ofstream file("members.dat", ios::binary | ios::app);
    file.write((char*)&m, sizeof(m));
    file.close();

    cout << "\nMember Registered Successfully!\n";
}

// Function to display all books
void displayBooks() {
    ifstream file("books.dat", ios::binary);
    Book b;

    cout << "\n========== BOOK LIST ==========\n";

    bool found = false;

    while (file.read((char*)&b, sizeof(b))) {
        found = true;

        cout << "\nBook ID: " << b.id;
        cout << "\nTitle: " << b.title;
        cout << "\nAuthor: " << b.author;
        cout << "\nTotal Copies: " << b.totalCopies;
        cout << "\nAvailable Copies: " << b.availableCopies;
        cout << "\n------------------------------\n";
    }

    if (!found) {
        cout << "No books available.\n";
    }

    file.close();
}

// Function to display all members
void displayMembers() {
    ifstream file("members.dat", ios::binary);
    Member m;

    cout << "\n========== MEMBER LIST ==========\n";

    bool found = false;

    while (file.read((char*)&m, sizeof(m))) {
        found = true;

        cout << "\nMember ID: " << m.id;
        cout << "\nMember Name: " << m.name;
        cout << "\n------------------------------\n";
    }

    if (!found) {
        cout << "No members registered.\n";
    }

    file.close();
}

// Function to search books by title or author
void searchBook() {
    ifstream file("books.dat", ios::binary);
    Book b;

    char keyword[100];

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEnter Book Title or Author to Search: ";
    cin.getline(keyword, 100);

    bool found = false;

    cout << "\n========== SEARCH RESULTS ==========\n";

    while (file.read((char*)&b, sizeof(b))) {

        string title = b.title;
        string author = b.author;
        string key = keyword;

        for (char &c : title)
            c = tolower((unsigned char)c);

        for (char &c : author)
            c = tolower((unsigned char)c);

        for (char &c : key)
            c = tolower((unsigned char)c);

        if (title.find(key) != string::npos ||
            author.find(key) != string::npos) {

            found = true;

            cout << "\nBook ID: " << b.id;
            cout << "\nTitle: " << b.title;
            cout << "\nAuthor: " << b.author;
            cout << "\nAvailable Copies: " << b.availableCopies;
            cout << "\n------------------------------\n";
        }
    }

    if (!found) {
        cout << "No matching book found.\n";
    }

    file.close();
}

// Function to update available book copies
bool updateBookCopies(int id, int change) {
    fstream file("books.dat",
                 ios::binary | ios::in | ios::out);

    Book b;

    while (true) {
        streampos position = file.tellg();

        if (!file.read((char*)&b, sizeof(b)))
            break;

        if (b.id == id) {

            if (b.availableCopies + change < 0 ||
                b.availableCopies + change > b.totalCopies) {
                file.close();
                return false;
            }

            b.availableCopies += change;

            file.seekp(position);
            file.write((char*)&b, sizeof(b));

            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// Function to issue a book
void issueBook() {
    int bookId, memberId;

    cout << "\nEnter Book ID: ";
    cin >> bookId;

    cout << "Enter Member ID: ";
    cin >> memberId;

    if (!bookExists(bookId)) {
        cout << "Book not found!\n";
        return;
    }

    if (!memberExists(memberId)) {
        cout << "Member not found!\n";
        return;
    }

    if (!updateBookCopies(bookId, -1)) {
        cout << "Book is currently unavailable!\n";
        return;
    }

    Issue issue;
    issue.bookId = bookId;
    issue.memberId = memberId;
    issue.active = true;

    ofstream file("issues.dat", ios::binary | ios::app);

    if (!file) {
        updateBookCopies(bookId, 1);
        cout << "Unable to save issue record!\n";
        return;
    }

    file.write((char*)&issue, sizeof(issue));
    file.close();

    cout << "\nBook Issued Successfully!\n";
}

// Function to return a book
void returnBook() {
    int bookId, memberId;

    cout << "\nEnter Book ID: ";
    cin >> bookId;

    cout << "Enter Member ID: ";
    cin >> memberId;

    fstream file("issues.dat",
                 ios::binary | ios::in | ios::out);

    Issue issue;
    bool found = false;

    while (true) {
        streampos position = file.tellg();

        if (!file.read((char*)&issue, sizeof(issue)))
            break;

        if (issue.bookId == bookId &&
            issue.memberId == memberId &&
            issue.active) {

            if (!updateBookCopies(bookId, 1)) {
                cout << "Unable to update book record!\n";
                file.close();
                return;
            }

            issue.active = false;

            file.seekp(position);
            file.write((char*)&issue, sizeof(issue));

            found = true;
            break;
        }
    }

    file.close();

    if (found) {
        cout << "\nBook Returned Successfully!\n";
    } else {
        cout << "\nNo active issue record found!\n";
    }
}

// Main Function
int main() {
    int choice;

    do {
        cout << "\n================================";
        cout << "\n     LIBRARY MANAGEMENT SYSTEM";
        cout << "\n================================";

        cout << "\n1. Add Book";
        cout << "\n2. Register Member";
        cout << "\n3. Display All Books";
        cout << "\n4. Display All Members";
        cout << "\n5. Search Book";
        cout << "\n6. Issue Book";
        cout << "\n7. Return Book";
        cout << "\n8. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addBook();
                break;

            case 2:
                addMember();
                break;

            case 3:
                displayBooks();
                break;

            case 4:
                displayMembers();
                break;

            case 5:
                searchBook();
                break;

            case 6:
                issueBook();
                break;

            case 7:
                returnBook();
                break;

            case 8:
                cout << "\nThank You for Using Library Management System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 8);

    return 0;
}
