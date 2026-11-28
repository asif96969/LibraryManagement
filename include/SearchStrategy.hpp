#pragma once
#include "Book.hpp"
/// Interface for interchangeable book search algorithms.
class SearchStrategy {
public:
    virtual ~SearchStrategy() = default;
    virtual bool matches(const Book& book, const std::string& query) const = 0;
};
/// Searches by title substring (case sensitive).
class TitleSearch : public SearchStrategy {
public:
    bool matches(const Book& book, const std::string& query) const override {
        return book.title.find(query) != std::string::npos;
    }
};
/// Searches by exact book ID.
class IdSearch : public SearchStrategy {
public:
    bool matches(const Book& book, const std::string& query) const override {
        return std::to_string(book.id) == query;
    }
};
