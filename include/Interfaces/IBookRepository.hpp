#pragma once
#include <string>
#include <vector>
#include "Data/Book.hpp"

class IBookRepository {
public:
    virtual ~IBookRepository() = default;

    virtual void Add(const Book& book) = 0;
    virtual void Remove(const Book& book) = 0;
    virtual void Update(const std::string& originalTitle, const Book& updatedBook) = 0;
    virtual Book* Find(const std::string& title) = 0;
    virtual const std::vector<Book>& GetAll() const = 0;
};
