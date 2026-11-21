#include <algorithm>
namespace OnlineFeatures { class Achievement {}; }
struct AchievementLess {
    bool operator()(OnlineFeatures::Achievement* const& a, OnlineFeatures::Achievement* const& b) const { return a < b; }
};
// FUNCTION: 0x00481B50 std::_Sort
template void std::_Sort(OnlineFeatures::Achievement**, OnlineFeatures::Achievement**, int, AchievementLess);
