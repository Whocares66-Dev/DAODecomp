#include <algorithm>

namespace OnlineFeatures {
class Achievement {};
}

struct AchievementLess {
    bool operator()(OnlineFeatures::Achievement* const& a, OnlineFeatures::Achievement* const& b) const {
        return a < b;
    }
};

// FUNCTION: 0x0047FEB0 std::_Sort_heap<OnlineFeatures::Achievement**,AchievementLess>
template void std::_Sort_heap<OnlineFeatures::Achievement**, AchievementLess>(OnlineFeatures::Achievement**, OnlineFeatures::Achievement**, AchievementLess);
