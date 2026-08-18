#pragma once
#include <algorithm>
#include "Interfaces/IBookRepository.hpp"

class InMemoryBookRepository : public IBookRepository {
public:
    void Add(const Book& book) override { books_.push_back(book); }

    void Remove(const Book& book) override {
        auto it = std::remove_if(books_.begin(), books_.end(), [&](const Book& b) {
            return b.getTitle() == book.getTitle() && b.getAuthor() == book.getAuthor();
        });
        books_.erase(it, books_.end());
    }

    void Update(const std::string& originalTitle, const Book& updatedBook) override {
        auto it = std::find_if(books_.begin(), books_.end(),
            [&](const Book& b) { return b.getTitle() == originalTitle; });
        if (it != books_.end()) {
            it->setTitle(updatedBook.getTitle());
            it->setAuthor(updatedBook.getAuthor());
        }
    }

    Book* Find(const std::string& title) override {
        auto it = std::find_if(books_.begin(), books_.end(),
            [&](const Book& b) { return b.getTitle() == title; });
        return it != books_.end() ? &(*it) : nullptr;
    }

    const std::vector<Book>& GetAll() const override { return books_; }

private:
    std::vector<Book> books_;
};
