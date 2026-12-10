#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

enum class Rank : int {
    BangZhu   = 0,
    FuBangZhu = 1,
    HuFa      = 2,
    ZhangLao  = 3,
    TangZhu   = 4,
    JingYing  = 5,
    BangZhong = 6
};

inline constexpr std::array<std::string_view, 7> kRankNames = {
    "\u5e2e\u4e3b", "\u526f\u5e2e\u4e3b", "\u62a4\u6cd5", "\u957f\u8001",
    "\u5802\u4e3b", "\u7cbe\u82f1", "\u5e2e\u4f17"
};

std::string_view rankName(Rank r) { return kRankNames[static_cast<std::size_t>(r)]; }

struct Member { std::string name; Rank rank; int contribution; };

int main() {
    std::vector<Member> members = {
        {"\u5c0f\u674e", Rank::JingYing,  120}, {"\u8001\u738b", Rank::BangZhu,  9999},
        {"\u963f\u5f3a", Rank::TangZhu,   300}, {"\u5c0f\u5f20", Rank::HuFa,      800},
        {"\u8001\u8d75", Rank::ZhangLao,  650}, {"\u5c0f\u9648", Rank::BangZhong,   5},
        {"\u5c0f\u5468", Rank::JingYing,  400}, {"\u5c0f\u5434", Rank::FuBangZhu, 900},
    };
    std::sort(members.begin(), members.end(), [](const Member& a, const Member& b) {
        if (a.rank != b.rank) return static_cast<int>(a.rank) < static_cast<int>(b.rank);
        if (a.contribution != b.contribution) return a.contribution > b.contribution;
        return a.name < b.name;
    });
    for (const auto& m : members)
        std::cout << rankName(m.rank) << "\t" << m.name << "\t" << m.contribution << "\n";
}