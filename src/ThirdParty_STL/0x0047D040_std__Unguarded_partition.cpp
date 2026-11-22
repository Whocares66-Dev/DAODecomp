#include <algorithm>

namespace OnlineFeatures {
class Achievement {
public:
    char pad0[0x3c];
    int secondary;      // +0x3c
    char pad40[0x120 - 0x40];
    int primary;        // +0x120
};
}

struct AchievementLess {
    bool operator()(OnlineFeatures::Achievement* a, OnlineFeatures::Achievement* b) const {
        return a->primary < b->primary || (a->primary == b->primary && a->secondary < b->secondary);
    }
};

// FUNCTION: 0x0047D040 std::_Unguarded_partition<OnlineFeatures::Achievement**,AchievementLess>
template std::pair<OnlineFeatures::Achievement**, OnlineFeatures::Achievement**> std::_Unguarded_partition<OnlineFeatures::Achievement**, AchievementLess>(OnlineFeatures::Achievement**, OnlineFeatures::Achievement**, AchievementLess);



