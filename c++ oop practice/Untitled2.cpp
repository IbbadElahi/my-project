#include <iostream>
#include <string>

using namespace std;

class LibraryBook {
private:
    int bookID;
    string title;
    double price;

    // Static count of active (currently alive) books
    static int totalBooks;

public:
    LibraryBook() {
        bookID = 0;
        title = "Untitled";
        price = 0.0;
        totalBooks++;
    }

    LibraryBook(int id, string t, double p) {
        bookID = id;
        title = t;
        price = p;
        totalBooks++;
    }

    void display() const {
        cout << "Book ID: " << bookID 
             << " | Title: " << title 
             << " | Price: $" << price << endl;
    }

    static void displayTotalBooks() {
        cout << ">> Current Active Books Alive: " << totalBooks << endl;
    }

    // Destructor decrements totalBooks
    ~LibraryBook() {
        totalBooks--;
        cout << "Book \"" << title << "\" destroyed. Remaining alive: " << totalBooks << endl;
    }
};

// Initialize static member variable
int LibraryBook::totalBooks = 0;

int main() {
    LibraryBook::displayTotalBooks();

    cout << "\nCreating b1 and b2..." << endl;
    LibraryBook b1(301, "Clean Code", 45.00);
    LibraryBook b2(302, "Design Patterns", 55.00);

    b1.display();
    b2.display();
    LibraryBook::displayTotalBooks();

    // Inner block demonstrating scope
    {
        cout << "\n--- Entering Local Scope Block ---" << endl;
        LibraryBook tempBook; // Default constructor
        tempBook.display();
        LibraryBook::displayTotalBooks();
        cout << "--- Exiting Local Scope Block ---" << endl;
    } // tempBook is destroyed here as it leaves this block!

    cout << "\nBack in main scope:" << endl;
    LibraryBook::displayTotalBooks();

    cout << "\nMain function terminating..." << endl;
    return 0;
}
