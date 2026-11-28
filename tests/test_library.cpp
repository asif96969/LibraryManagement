#include "Library.hpp"
#include <iostream>
#include <string>
#define CHECK(condition) do { if (!(condition)) { std::cerr << "Failed: " #condition << '\n'; return 1; } } while(false)
int main(int argc, char** argv) {
    if (argc != 2) return 1;
    std::string test = argv[1];
    Library library;
    if (test == "add") {
        CHECK(library.addBook(1, "C++ Basics"));
        CHECK(!library.addBook(1, "Duplicate"));
        CHECK(!library.addBook(0, "Invalid"));
        CHECK(!library.addBook(2, ""));
        CHECK(library.allBooks().size() == 1);
    } else if (test == "borrow") {
        CHECK(library.addBook(1, "C++"));
        CHECK(library.borrowBook(1));
        CHECK(library.allBooks()[0].borrowed);
        CHECK(!library.borrowBook(1));
        CHECK(!library.borrowBook(9));
    } else if (test == "return") {
        CHECK(library.addBook(1, "C++"));
        CHECK(!library.returnBook(1));
        CHECK(library.borrowBook(1));
        CHECK(library.returnBook(1));
        CHECK(!library.allBooks()[0].borrowed);
        CHECK(!library.returnBook(9));
    } else if (test == "search") {
        CHECK(library.addBook(1, "C++ Basics"));
        CHECK(library.addBook(2, "Python"));
        TitleSearch title; IdSearch id;
        CHECK(library.search("Basics", title).size() == 1);
        CHECK(library.search("Java", title).empty());
        CHECK(library.search("2", id).at(0).title == "Python");
        CHECK(library.search("9", id).empty());
    } else return 1;
    return 0;
}
