#pragma once
#include <algorithm>
#include <unordered_map>
#include <vector>
#include "Data/Book.hpp"
#include "Data/Member.hpp"

// Owns lending state: which member currently has which books borrowed.
class BorrowingManager {
public:
    void BorrowBook(const Member& member, const Book& book) { borrowedBooks_[member].push_back(book); }

    void ReturnBook(const Member& member, const Book& book) {
        auto it = borrowedBooks_.find(member);
        if (it != borrowedBooks_.end()) {
            auto& list = it->second;
            auto jt = std::remove_if(list.begin(), list.end(), [&](const Book& b) {
                return b.getTitle() == book.getTitle() && b.getAuthor() == book.getAuthor();
            });
            list.erase(jt, list.end());
        }
    }

    std::vector<Book> ViewBorrowedBooks(const Member& member) const {
        auto it = borrowedBooks_.find(member);
        if (it != borrowedBooks_.end()) return it->second;
        return {};
    }

    void ClearBorrowedBooks(const Member& member) { borrowedBooks_.erase(member); }

private:
    std::unordered_map<Member, std::vector<Book>> borrowedBooks_;
};
