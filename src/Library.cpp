#include "Library.hpp"
bool Library::addBook(int id, const std::string& title) {
    if (id <= 0 || title.empty()) return false;
    for (const auto& book : books) if (book.id == id) return false;
    books.push_back({id, title, false});
    return true;
}
bool Library::borrowBook(int id) {
    for (auto& book : books) {
        if (book.id == id && !book.borrowed) {
            book.borrowed = true;
            return true;
        }
    }
    return false;
}
bool Library::returnBook(int id) {
    for (auto& book : books) {
        if (book.id == id && book.borrowed) {
            book.borrowed = false;
            return true;
        }
    }
    return false;
}
const std::vector<Book>& Library::allBooks() const { return books; }
std::vector<Book> Library::search(const std::string& query, const SearchStrategy& strategy) const {
    std::vector<Book> results;
    for (const auto& book : books) if (strategy.matches(book, query)) results.push_back(book);
    return results;
}
