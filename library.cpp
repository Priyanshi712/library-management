#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// ---------------- BOOK CLASS ----------------
class Book {
public:
    int id;
    char title[50];
    char author[50];
    bool issued;

    void input() {
        cout << "\nEnter Book ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Title: ";
        cin.getline(title, 50);

        cout << "Enter Author: ";
        cin.getline(author, 50);

        issued = false;
    }

    void display() {
        cout << "\nID: " << id;
        cout << "\nTitle: " << title;
        cout << "\nAuthor: " << author;
        cout << "\nStatus: " << (issued ? "Issued" : "Available") << endl;
    }
};

// ---------------- MEMBER CLASS ----------------
class Member {
public:
    int id;
    char name[50];

    void input() {
        cout << "\nEnter Member ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Name: ";
        cin.getline(name, 50);
    }
};

// ---------------- ISSUE CLASS ----------------
class Issue {
public:
    int bookID;
    int memberID;
};

// ---------------- CHECK MEMBER ----------------
bool memberExists(int memberID) {
    Member m;
    ifstream file("members.dat", ios::binary);

    while (file.read((char*)&m, sizeof(m))) {
        if (m.id == memberID) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// ---------------- ADD BOOK ----------------
void addBook() {
    Book b, temp;
    ifstream check("books.dat", ios::binary);

    b.input();

    // Duplicate ID check
    while (check.read((char*)&temp, sizeof(temp))) {
        if (temp.id == b.id) {
            cout << "\nBook ID already exists!\n";
            check.close();
            return;
        }
    }
    check.close();

    ofstream file("books.dat", ios::binary | ios::app);
    file.write((char*)&b, sizeof(b));
    file.close();

    cout << "\nBook Added Successfully!\n";
}

// ---------------- ADD MEMBER ----------------
void addMember() {
    Member m, temp;
    ifstream check("members.dat", ios::binary);

    m.input();

    while (check.read((char*)&temp, sizeof(temp))) {
        if (temp.id == m.id) {
            cout << "\nMember ID already exists!\n";
            check.close();
            return;
        }
    }
    check.close();

    ofstream file("members.dat", ios::binary | ios::app);
    file.write((char*)&m, sizeof(m));
    file.close();

    cout << "\nMember Added Successfully!\n";
}

// ---------------- DISPLAY BOOKS ----------------
void displayBooks() {
    Book b;
    ifstream file("books.dat", ios::binary);

    if (!file) {
        cout << "\nNo books found!\n";
        return;
    }

    while (file.read((char*)&b, sizeof(b))) {
        b.display();
        cout << "---------------------";
    }

    file.close();
}

// ---------------- SEARCH BOOK ----------------
void searchBook() {
    Book b;
    ifstream file("books.dat", ios::binary);

    char search[50];
    cin.ignore();
    cout << "Enter Title or Author: ";
    cin.getline(search, 50);

    bool found = false;

    while (file.read((char*)&b, sizeof(b))) {
        if (strcmp(b.title, search) == 0 || strcmp(b.author, search) == 0) {
            b.display();
            found = true;
        }
    }

    if (!found)
        cout << "\nBook not found!\n";

    file.close();
}

// ---------------- ISSUE BOOK ----------------
void issueBook() {
    Book b;
    Issue i;

    fstream file("books.dat", ios::binary | ios::in | ios::out);
    ofstream issueFile("issue.dat", ios::binary | ios::app);

    cout << "\nEnter Book ID: ";
    cin >> i.bookID;

    cout << "Enter Member ID: ";
    cin >> i.memberID;

    // Check member exists
    if (!memberExists(i.memberID)) {
        cout << "\nInvalid Member ID!\n";
        return;
    }

    while (file.read((char*)&b, sizeof(b))) {
        if (b.id == i.bookID) {
            if (!b.issued) {
                b.issued = true;

                file.seekp(-sizeof(b), ios::cur);
                file.write((char*)&b, sizeof(b));

                issueFile.write((char*)&i, sizeof(i));

                cout << "\nBook Issued Successfully!\n";
            } else {
                cout << "\nBook already issued!\n";
            }

            file.close();
            issueFile.close();
            return;
        }
    }

    cout << "\nBook not found!\n";
    file.close();
    issueFile.close();
}

// ---------------- RETURN BOOK ----------------
void returnBook() {
    Book b;
    fstream file("books.dat", ios::binary | ios::in | ios::out);

    int id;
    cout << "\nEnter Book ID: ";
    cin >> id;

    while (file.read((char*)&b, sizeof(b))) {
        if (b.id == id) {
            if (b.issued) {
                b.issued = false;

                file.seekp(-sizeof(b), ios::cur);
                file.write((char*)&b, sizeof(b));

                cout << "\nBook Returned Successfully!\n";
            } else {
                cout << "\nBook was not issued!\n";
            }

            file.close();
            return;
        }
    }

    cout << "\nBook not found!\n";
    file.close();
}

// ---------------- MAIN ----------------
int main() {
    int choice;

    do {
        cout << "\n====== LIBRARY MANAGEMENT SYSTEM ======\n";
        cout << "1. Add Book\n";
        cout << "2. Add Member\n";
        cout << "3. Display Books\n";
        cout << "4. Search Book\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: addMember(); break;
            case 3: displayBooks(); break;
            case 4: searchBook(); break;
            case 5: issueBook(); break;
            case 6: returnBook(); break;
            case 7: cout << "\nExiting...\n"; break;
            default: cout << "\nInvalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}