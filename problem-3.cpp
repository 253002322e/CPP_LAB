#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
using namespace std;

class Book {
private:
    string isbn;
    string title;
    string author;
    double price;
    bool isAvailable;

public:
    Book() : isbn(""), title(""), author(""), price(0.0), isAvailable(true) {}

    Book(string i, string t, string a, double p) {
        isbn = i;
        title = t;
        author = a;
        price = p;
        isAvailable = true;
    }

    void displayBook() {
        cout << "\n============================\n";
        cout << "ISBN: " << isbn << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Price: " << fixed << setprecision(2) << price << endl;
        cout << "Status: " << (isAvailable ? "Available" : "Borrowed") << endl;
        cout << "============================\n";
    }

    string getISBN() { return isbn; }
    string getTitle() { return title; }
    double getPrice() { return price; }
    bool getAvailability() { return isAvailable; }

    void setAvailability(bool avail) { isAvailable = avail; }
};

class Library {
private:
    vector<Book> books;

public:
    void addBook() {
        string isbn, title, author;
        double price;

        cin.ignore();
        cout << "Enter ISBN: ";
        getline(cin, isbn);
        cout << "Enter Title: ";
        getline(cin, title);
        cout << "Enter Author: ";
        getline(cin, author);
        cout << "Enter Price: ";
        cin >> price;

        for (size_t i = 0; i < books.size(); i++) {
            if (books[i].getISBN() == isbn) {
                cout << "Book with this ISBN already exists!\n";
                return;
            }
        }

        Book newBook(isbn, title, author, price);
        books.push_back(newBook);
        cout << "Book added successfully!\n";
    }

    Book* findBookByISBN(string isbn) {
        for (size_t i = 0; i < books.size(); i++) {
            if (books[i].getISBN() == isbn) {
                return &books[i];
            }
        }
        return NULL;
    }

    void searchBook() {
        string isbn, title;
        int choice;

        cout << "Search by:\n1. ISBN\n2. Title\nEnter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            cout << "Enter ISBN: ";
            getline(cin, isbn);
            Book* book = findBookByISBN(isbn);
            if (book) {
                book->displayBook();
            } else {
                cout << "Book not found!\n";
            }
        } else if (choice == 2) {
            cout << "Enter Title: ";
            getline(cin, title);
            bool found = false;
            for (size_t i = 0; i < books.size(); i++) {
                if (books[i].getTitle() == title) {
                    books[i].displayBook();
                    found = true;
                }
            }
            if (!found) {
                cout << "Book not found!\n";
            }
        } else {
            cout << "Invalid choice!\n";
        }
    }

    void borrowBook() {
        string isbn;
        cin.ignore();
        cout << "Enter ISBN of book to borrow: ";
        getline(cin, isbn);

        Book* book = findBookByISBN(isbn);
        if (book) {
            if (book->getAvailability()) {
                book->setAvailability(false);
                cout << "Book borrowed successfully!\n";
            } else {
                cout << "Book is already borrowed!\n";
            }
        } else {
            cout << "Book not found!\n";
        }
    }

    void returnBook() {
        string isbn;
        cin.ignore();
        cout << "Enter ISBN of book to return: ";
        getline(cin, isbn);

        Book* book = findBookByISBN(isbn);
        if (book) {
            if (!book->getAvailability()) {
                book->setAvailability(true);
                cout << "Book returned successfully!\n";
            } else {
                cout << "Book is already available!\n";
            }
        } else {
            cout << "Book not found!\n";
        }
    }

    void displayUnavailableBooks() {
        bool found = false;
        cout << "\n========= UNAVAILABLE BOOKS =========\n";
        for (size_t i = 0; i < books.size(); i++) {
            if (!books[i].getAvailability()) {
                books[i].displayBook();
                found = true;
            }
        }
        if (!found) {
            cout << "No unavailable books!\n";
        }
    }

    void calculateTotalLibraryValue() {
        double total = 0;
        for (size_t i = 0; i < books.size(); i++) {
            total += books[i].getPrice();
        }
        cout << "\nTotal Library Value: " << fixed << setprecision(2) << total << endl;
    }

    void displayAllBooks() {
        if (books.empty()) {
            cout << "No books in the library!\n";
            return;
        }

        cout << "\n========= ALL BOOKS =========\n";
        for (size_t i = 0; i < books.size(); i++) {
            books[i].displayBook();
        }
    }
};

int main() {
    Library library;
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Book\n";
        cout << "2. Search Book\n";
        cout << "3. Borrow Book\n";
        cout << "4. Return Book\n";
        cout << "5. Display Unavailable Books\n";
        cout << "6. Calculate Total Library Value\n";
        cout << "7. Display All Books\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                library.addBook();
                break;
            case 2:
                library.searchBook();
                break;
            case 3:
                library.borrowBook();
                break;
            case 4:
                library.returnBook();
                break;
            case 5:
                library.displayUnavailableBooks();
                break;
            case 6:
                library.calculateTotalLibraryValue();
                break;
            case 7:
                library.displayAllBooks();
                break;
            case 8:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 8);

    return 0;
}