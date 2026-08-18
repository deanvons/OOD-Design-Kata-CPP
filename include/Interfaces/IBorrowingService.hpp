#pragma once
#include <vector>
#include "Data/Book.hpp"
#include "Data/Member.hpp"

class IBorrowingService {
public:
    virtual ~IBorrowingService() = default;

    virtual void Borrow(const Member& member, const Book& book) = 0;
    virtual void Return(const Member& member, const Book& book) = 0;
    virtual std::vector<Book> ViewBorrowedBooks(const Member& member) const = 0;

    // Drops all borrowing records for a member, e.g. when the member is removed.
    virtual void ClearBorrowedBooks(const Member& member) = 0;
};
