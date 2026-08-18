#pragma once
#include <string>
#include <vector>
#include "Data/Member.hpp"

class IMemberRepository {
public:
    virtual ~IMemberRepository() = default;

    virtual void Register(const Member& member) = 0;
    virtual void Remove(const Member& member) = 0;
    virtual void Update(const std::string& memberId, const Member& updatedMember) = 0;
    virtual Member* Find(const std::string& memberId) = 0;
    virtual const std::vector<Member>& GetAll() const = 0;
};
