#pragma once
#include <algorithm>
#include <string>
#include <vector>
#include "Data/Book.hpp"

// Owns the book catalog: adding, removing, updating, and finding books.
class BookManager {
public:
    void AddBook(const Book& book) { books_.push_back(book); }

    void RemoveBook(const Book& book) {
        auto it = std::remove_if(books_.begin(), books_.end(), [&](const Book& b) {
            return b.getTitle() == book.getTitle() && b.getAuthor() == book.getAuthor();
        });
        books_.erase(it, books_.end());
    }

    void UpdateBook(const std::string& originalTitle, const Book& updatedBook) {
        auto it = std::find_if(books_.begin(), books_.end(),
            [&](const Book& b) { return b.getTitle() == originalTitle; });
        if (it != books_.end()) {
            it->setTitle(updatedBook.getTitle());
            it->setAuthor(updatedBook.getAuthor());
        }
    }

    Book* FindBook(const std::string& title) {
        auto it = std::find_if(books_.begin(), books_.end(),
            [&](const Book& b) { return b.getTitle() == title; });
        return it != books_.end() ? &(*it) : nullptr;
    }

    const std::vector<Book>& GetBooks() const { return books_; }

private:
    std::vector<Book> books_;
};
