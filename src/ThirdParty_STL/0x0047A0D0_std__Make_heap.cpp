#include <algorithm>

namespace OnlineFeatures {
class Achievement {};
}

struct AchievementLess {
    bool operator()(OnlineFeatures::Achievement* const& a, OnlineFeatures::Achievement* const& b) const {
        return a < b;
    }
};

// FUNCTION: 0x0047A0D0 std::_Make_heap<OnlineFeatures::Achievement**,int,OnlineFeatures::Achievement*,AchievementLess>
template void std::_Make_heap<OnlineFeatures::Achievement**, int, OnlineFeatures::Achievement*, AchievementLess>(OnlineFeatures::Achievement**, OnlineFeatures::Achievement**, AchievementLess, int*, OnlineFeatures::Achievement**);
