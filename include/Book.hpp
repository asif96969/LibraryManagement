#pragma once
#include <string>
/// Represents a library book and its borrowing state.
struct Book {
    int id;
    std::string title;
    bool borrowed = false;
};
