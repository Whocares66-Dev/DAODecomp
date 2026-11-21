#include <algorithm>
namespace OnlineFeatures { struct Achievement { char pad0[0x3c]; int unk3C; char pad40[0xe0]; int unk120; }; }
struct AchievementLess {
    bool operator()(OnlineFeatures::Achievement* a, OnlineFeatures::Achievement* b) const {
        return a->unk120 < b->unk120 || (a->unk120 == b->unk120 && a->unk3C < b->unk3C);
    }
};
// FUNCTION: 0x00478930 std::_Med3
template void std::_Med3(OnlineFeatures::Achievement**, OnlineFeatures::Achievement**, OnlineFeatures::Achievement**, AchievementLess);
