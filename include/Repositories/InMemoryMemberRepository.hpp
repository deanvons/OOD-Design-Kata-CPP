#pragma once
#include <algorithm>
#include "Interfaces/IMemberRepository.hpp"

class InMemoryMemberRepository : public IMemberRepository {
public:
    void Register(const Member& member) override { members_.push_back(member); }

    void Remove(const Member& member) override {
        auto it = std::remove_if(members_.begin(), members_.end(),
            [&](const Member& m) { return m.getMemberId() == member.getMemberId(); });
        members_.erase(it, members_.end());
    }

    void Update(const std::string& memberId, const Member& updatedMember) override {
        auto it = std::find_if(members_.begin(), members_.end(),
            [&](const Member& m) { return m.getMemberId() == memberId; });
        if (it != members_.end()) {
            it->setName(updatedMember.getName());
            it->setMemberId(updatedMember.getMemberId());
        }
    }

    Member* Find(const std::string& memberId) override {
        auto it = std::find_if(members_.begin(), members_.end(),
            [&](const Member& m) { return m.getMemberId() == memberId; });
        return it != members_.end() ? &(*it) : nullptr;
    }

    const std::vector<Member>& GetAll() const override { return members_; }

private:
    std::vector<Member> members_;
};
