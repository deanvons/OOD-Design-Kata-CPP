#pragma once
#include "BookManager.hpp"
#include "MemberManager.hpp"
#include "BorrowingManager.hpp"

// Orchestrates the library: delegates each concern to the manager responsible for it.
class LibraryManager {
public:
    LibraryManager() = default;

    void AddBook(const Book& book) { bookManager_.AddBook(book); }
    void RemoveBook(const Book& book) { bookManager_.RemoveBook(book); }
    void UpdateBook(const std::string& originalTitle, const Book& updatedBook) {
        bookManager_.UpdateBook(originalTitle, updatedBook);
    }
    Book* FindBook(const std::string& title) { return bookManager_.FindBook(title); }
    const std::vector<Book>& GetBooks() const { return bookManager_.GetBooks(); }

    void RegisterMember(const Member& member) { memberManager_.RegisterMember(member); }
    void RemoveMember(const Member& member) {
        memberManager_.RemoveMember(member);
        borrowingManager_.ClearBorrowedBooks(member);
    }
    void UpdateMember(const std::string& memberId, const Member& updatedMember) {
        memberManager_.UpdateMember(memberId, updatedMember);
    }
    Member* FindMember(const std::string& memberId) { return memberManager_.FindMember(memberId); }
    const std::vector<Member>& GetMembers() const { return memberManager_.GetMembers(); }

    void BorrowBook(const Member& member, const Book& book) { borrowingManager_.BorrowBook(member, book); }
    void ReturnBook(const Member& member, const Book& book) { borrowingManager_.ReturnBook(member, book); }
    std::vector<Book> ViewBorrowedBooks(const Member& member) const {
        return borrowingManager_.ViewBorrowedBooks(member);
    }

private:
    BookManager bookManager_;
    MemberManager memberManager_;
    BorrowingManager borrowingManager_;
};
