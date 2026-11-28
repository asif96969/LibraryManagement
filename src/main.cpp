#include "Library.hpp"
#include <iostream>
#include <sstream>
/// Reads an integer without leaving invalid data in the input stream.
bool readInt(const std::string& prompt, int& value) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    std::istringstream input(line);
    char extra;
    return (input >> value) && !(input >> extra);
}
/// Prints books and their availability.
void display(const std::vector<Book>& books) {
    if (books.empty()) std::cout << "No books found.\n";
    for (const auto& book : books)
        std::cout << book.id << " | " << book.title << " | "
                  << (book.borrowed ? "Borrowed" : "Available") << '\n';
}
int main() {
    Library library;
    TitleSearch titleSearch;
    IdSearch idSearch;
    while (true) {
        std::cout << "\nLibrary Management\n1. Add book\n2. Display books\n3. Search by title\n4. Search by ID\n5. Borrow\n6. Return\n0. Exit\n";
        int choice, id;
        std::string query;
        if (!readInt("Choice: ", choice)) {
            if (!std::cin) break;
            std::cout << "Invalid input.\n"; continue;
        }
        switch (choice) {
        case 0: return 0;
        case 1:
            if (!readInt("Book ID: ", id)) { std::cout << "Invalid ID.\n"; break; }
            std::cout << "Title: ";
            if (!std::getline(std::cin, query)) return 0;
            std::cout << (library.addBook(id, query) ? "Book added.\n" : "Cannot add book.\n"); break;
        case 2: display(library.allBooks()); break;
        case 3: case 4:
            std::cout << "Search: ";
            if (!std::getline(std::cin, query)) return 0;
            if (choice == 3) display(library.search(query, titleSearch));
            else display(library.search(query, idSearch));
            break;
        case 5: case 6:
            if (!readInt("Book ID: ", id)) { std::cout << "Invalid ID.\n"; break; }
            std::cout << ((choice == 5 ? library.borrowBook(id) : library.returnBook(id)) ? "Success.\n" : "Operation failed.\n"); break;
        default: std::cout << "Invalid choice.\n";
        }
    }
}
