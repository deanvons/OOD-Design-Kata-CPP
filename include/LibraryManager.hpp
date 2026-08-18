#pragma once
#include "Interfaces/IBookRepository.hpp"
#include "Interfaces/IMemberRepository.hpp"
#include "Interfaces/IBorrowingService.hpp"

// Thin facade coordinating book/member/borrowing collaborators.
// Depends only on abstractions (DIP); concrete storage is chosen by the caller.
class LibraryManager {
public:
    LibraryManager(IBookRepository& bookRepository,
                    IMemberRepository& memberRepository,
                    IBorrowingService& borrowingService)
        : bookRepository_(bookRepository),
          memberRepository_(memberRepository),
          borrowingService_(borrowingService) {}

    void AddBook(const Book& book) { bookRepository_.Add(book); }
    void RemoveBook(const Book& book) { bookRepository_.Remove(book); }
    void UpdateBook(const std::string& originalTitle, const Book& updatedBook) {
        bookRepository_.Update(originalTitle, updatedBook);
    }
    Book* FindBook(const std::string& title) { return bookRepository_.Find(title); }
    const std::vector<Book>& GetBooks() const { return bookRepository_.GetAll(); }

    void RegisterMember(const Member& member) { memberRepository_.Register(member); }
    void RemoveMember(const Member& member) {
        memberRepository_.Remove(member);
        borrowingService_.ClearBorrowedBooks(member);
    }
    void UpdateMember(const std::string& memberId, const Member& updatedMember) {
        memberRepository_.Update(memberId, updatedMember);
    }
    Member* FindMember(const std::string& memberId) { return memberRepository_.Find(memberId); }
    const std::vector<Member>& GetMembers() const { return memberRepository_.GetAll(); }

    void BorrowBook(const Member& member, const Book& book) { borrowingService_.Borrow(member, book); }
    void ReturnBook(const Member& member, const Book& book) { borrowingService_.Return(member, book); }
    std::vector<Book> ViewBorrowedBooks(const Member& member) const {
        return borrowingService_.ViewBorrowedBooks(member);
    }

private:
    IBookRepository& bookRepository_;
    IMemberRepository& memberRepository_;
    IBorrowingService& borrowingService_;
};
