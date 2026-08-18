#include <iostream>

#include "LibraryManager.hpp"
#include "Repositories/InMemoryBookRepository.hpp"
#include "Repositories/InMemoryMemberRepository.hpp"
#include "Services/InMemoryBorrowingService.hpp"

namespace {

void PrintBooks(const std::vector<Book>& books) {
    if (books.empty()) {
        std::cout << "  (none)\n";
        return;
    }
    for (const auto& book : books) {
        std::cout << "  \"" << book.getTitle() << "\" by " << book.getAuthor() << "\n";
    }
}

}  // namespace

int main() {
    InMemoryBookRepository bookRepository;
    InMemoryMemberRepository memberRepository;
    InMemoryBorrowingService borrowingService;
    LibraryManager library(bookRepository, memberRepository, borrowingService);

    Book book1("The Pragmatic Programmer", "Andrew Hunt");
    Book book2("Clean Code", "Robert C. Martin");
    library.AddBook(book1);
    library.AddBook(book2);

    Member member("Ada Lovelace", "M001");
    library.RegisterMember(member);

    library.BorrowBook(member, book1);

    std::cout << "Books in library:\n";
    PrintBooks(library.GetBooks());

    std::cout << "\nBooks borrowed by " << member.getName() << ":\n";
    PrintBooks(library.ViewBorrowedBooks(member));

    library.ReturnBook(member, book1);

    std::cout << "\nAfter returning, books borrowed by " << member.getName() << ":\n";
    PrintBooks(library.ViewBorrowedBooks(member));

    return 0;
}
