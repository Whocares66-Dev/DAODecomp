#include <algorithm>
namespace OnlineFeatures { struct Achievement { char pad0[0x3c]; int unk3C; char pad40[0xe0]; int unk120; }; }
struct AchievementLess { bool operator()(const OnlineFeatures::Achievement* a, const OnlineFeatures::Achievement* b) const { return a->unk120 < b->unk120 || (a->unk120 == b->unk120 && a->unk3C < b->unk3C); } };
// FUNCTION: 0x0047D270 std::_Insertion_sort<OnlineFeatures::Achievement**,AchievementLess>
template void std::_Insertion_sort(OnlineFeatures::Achievement**, OnlineFeatures::Achievement**, AchievementLess);
