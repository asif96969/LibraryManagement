#include "Library.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>

// A persistent command interface for the local web server.
// All book operations delegate to the same Library class as the console.
static std::string hex(const std::string& value) {
    static const char digits[] = "0123456789abcdef";
    std::string result;
    for (unsigned char c : value) { result += digits[c >> 4]; result += digits[c & 15]; }
    return result;
}
static std::string unhex(const std::string& value) {
    std::string result;
    for (std::size_t i = 0; i + 1 < value.size(); i += 2)
        result += static_cast<char>(std::stoi(value.substr(i, 2), nullptr, 16));
    return result;
}
int main() {
    Library library;
    TitleSearch titleSearch;
    IdSearch idSearch;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string op, encoded;
        int id = 0;
        input >> op;
        bool ok = true;
        std::string message;
        std::vector<Book> result;
        if (op == "add") {
            input >> id >> encoded;
            ok = library.addBook(id, unhex(encoded));
            message = ok ? "Book added." : "Cannot add book: invalid or duplicate ID, or empty title.";
        } else if (op == "borrow" || op == "return") {
            input >> id;
            ok = op == "borrow" ? library.borrowBook(id) : library.returnBook(id);
            message = ok ? "Operation successful." : "Operation failed: check book ID and availability.";
        } else if (op == "title" || op == "id") {
            input >> encoded;
            result = library.search(unhex(encoded), op == "title" ? static_cast<const SearchStrategy&>(titleSearch) : static_cast<const SearchStrategy&>(idSearch));
            message = result.empty() ? "No books found." : "Search completed.";
        } else if (op == "list") {
            message = "Displaying all books.";
        } else { ok = false; message = "Unknown operation."; }
        if (op != "title" && op != "id") result = library.allBooks();
        std::cout << (ok ? 1 : 0) << '\t' << hex(message) << '\t' << result.size() << '\n';
        for (const auto& b : result) std::cout << b.id << '\t' << (b.borrowed ? 1 : 0) << '\t' << hex(b.title) << '\n';
        std::cout << std::flush;
    }
}
