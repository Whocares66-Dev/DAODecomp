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
    bool operator()(OnlineFeatures::Achievement* const& a, OnlineFeatures::Achievement* const& b) const {
        if (a->primary != b->primary)
            return a->primary < b->primary;
        return a->secondary < b->secondary;
    }
};

// FUNCTION: 0x0047A020 std::_Median<OnlineFeatures::Achievement**,AchievementLess>
template void std::_Median<OnlineFeatures::Achievement**, AchievementLess>(OnlineFeatures::Achievement**, OnlineFeatures::Achievement**, OnlineFeatures::Achievement**, AchievementLess);
