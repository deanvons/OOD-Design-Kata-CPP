#pragma once
#include <algorithm>
#include <string>
#include <vector>
#include "Data/Member.hpp"

// Owns member registration: registering, removing, updating, and finding members.
class MemberManager {
public:
    void RegisterMember(const Member& member) { members_.push_back(member); }

    void RemoveMember(const Member& member) {
        auto it = std::remove_if(members_.begin(), members_.end(),
            [&](const Member& m) { return m.getMemberId() == member.getMemberId(); });
        members_.erase(it, members_.end());
    }

    void UpdateMember(const std::string& memberId, const Member& updatedMember) {
        auto it = std::find_if(members_.begin(), members_.end(),
            [&](const Member& m) { return m.getMemberId() == memberId; });
        if (it != members_.end()) {
            it->setName(updatedMember.getName());
            it->setMemberId(updatedMember.getMemberId());
        }
    }

    Member* FindMember(const std::string& memberId) {
        auto it = std::find_if(members_.begin(), members_.end(),
            [&](const Member& m) { return m.getMemberId() == memberId; });
        return it != members_.end() ? &(*it) : nullptr;
    }

    const std::vector<Member>& GetMembers() const { return members_; }

private:
    std::vector<Member> members_;
};
