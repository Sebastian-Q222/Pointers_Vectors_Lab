#include <iostream>
#include <vector>
#include <string>

class Book {
private:
    std::string title;
    std::string author;
    double price;

public:
    // Constructor 
    Book(std::string t, std::string a, double p) {
        title = t;
        author = a;
        price = p;
    }

    void displayInfo() const {
        std::cout << "Title: " << title
            << ", Author: " << author
            << ", Price: $" << price << std::endl;
    }
};

class Inventory {
private:
    // Vector of pointers to Book objects
    std::vector<Book*> books;  

public:
    // Add a book pointer to inventory
    void addBook(Book* bookPtr) {
        books.push_back(bookPtr);
    }

    // Display all books
    void displayAll() const {
        if (books.empty()) {
            std::cout << "Inventory is empty." << std::endl;
            return;
        }
        for (size_t i = 0; i < books.size(); ++i) {
            std::cout << i << ": ";
            books[i]->displayInfo();
        }
    }

    // Remove a book at a given index
    void removeBook(int index) {
        if (index < 0 || index >= static_cast<int>(books.size())) {
            std::cout << "Invalid index sorry!" << std::endl;
            return;
        }
        // Deallocate memory
        delete books[index];
        // Remove pointer from vector
        books.erase(books.begin() + index); 
        //Successfully removes the book
        std::cout << "Book removed successfully." << std::endl; 
    }

    // Destructor
    ~Inventory() {
        for (Book* bookPtr : books) {
            // Free each dynamically allocated Book
            delete bookPtr;  
        }
        books.clear();
    }
};

int main() {
    Inventory store;
    int choice;

    do {
        std::cout << "\n--- Book Inventory Menu ---\n";
        std::cout << "Enter a number between 1-5\n";
        std::cout << "1. Add New Book\n";
        std::cout << "2. Display All Books\n";
        std::cout << "3. Remove Book\n";
        std::cout << "4. Quit\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        // Ignore newline left in input buffer
        std::cin.ignore(); 

        switch (choice) {
            // Adding a book, with title, name, and price
        case 1: {
            std::string title, author;
            double price;
            std::cout << "Enter book title: ";
            std::getline(std::cin, title);
            std::cout << "Enter author name: ";
            std::getline(std::cin, author);
            std::cout << "Enter price: ";
            std::cin >> price;
            std::cin.ignore(); // Clear newline
            Book* newBook = new Book(title, author, price);
            store.addBook(newBook);
            std::cout << "Book added successfully!" << std::endl;
            break;
        }
              // Displays any book index
        case 2:
            store.displayAll();
            break;
            // Displays book index and choose which one to remove
        case 3: {
            int index;
            store.displayAll();
            std::cout << "Enter index of book to remove: ";
            std::cin >> index;
            store.removeBook(index);
            break;
        }
        case 4:
            //Exciting program
            std::cout << "Exiting program. Goodbye!" << std::endl;
            break;
        default:
            // Did an number greater than 4 or invalid text for choice
            std::cout << "Invalid choice, try again." << std::endl;
        }
    } while (choice != 4);

    return 0;
}
