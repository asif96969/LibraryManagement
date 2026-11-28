#pragma once
#include "SearchStrategy.hpp"
#include <vector>
/// Manages the collection and borrowing operations.
class Library {
    std::vector<Book> books;
public:
    /// Adds a book; rejects duplicate IDs, nonpositive IDs and empty titles.
    bool addBook(int id, const std::string& title);
    /// Borrows an available book by ID.
    bool borrowBook(int id);
    /// Returns a borrowed book by ID.
    bool returnBook(int id);
    /// Returns the current collection.
    const std::vector<Book>& allBooks() const;
    /// Finds books using the supplied search strategy.
    std::vector<Book> search(const std::string& query, const SearchStrategy& strategy) const;
};
