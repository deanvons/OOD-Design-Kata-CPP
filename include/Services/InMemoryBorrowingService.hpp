#pragma once
#include <algorithm>
#include <unordered_map>
#include "Interfaces/IBorrowingService.hpp"

class InMemoryBorrowingService : public IBorrowingService {
public:
    void Borrow(const Member& member, const Book& book) override {
        borrowedBooks_[member].push_back(book);
    }

    void Return(const Member& member, const Book& book) override {
        auto it = borrowedBooks_.find(member);
        if (it != borrowedBooks_.end()) {
            auto& list = it->second;
            auto jt = std::remove_if(list.begin(), list.end(), [&](const Book& b) {
                return b.getTitle() == book.getTitle() && b.getAuthor() == book.getAuthor();
            });
            list.erase(jt, list.end());
        }
    }

    std::vector<Book> ViewBorrowedBooks(const Member& member) const override {
        auto it = borrowedBooks_.find(member);
        if (it != borrowedBooks_.end()) return it->second;
        return {};
    }

    void ClearBorrowedBooks(const Member& member) override { borrowedBooks_.erase(member); }

private:
    std::unordered_map<Member, std::vector<Book>> borrowedBooks_;
};
