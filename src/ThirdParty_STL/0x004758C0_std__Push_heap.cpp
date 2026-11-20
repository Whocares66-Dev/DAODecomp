#include <algorithm>
namespace OnlineFeatures {
struct Achievement { char pad0[0x3c]; int unk3C; char pad40[0xe0]; int unk120; };
}
struct AchievementLess {
    bool operator()(OnlineFeatures::Achievement* a, OnlineFeatures::Achievement* b) const {
        return a->unk120 < b->unk120 || (a->unk120 == b->unk120 && a->unk3C < b->unk3C);
    }
};
// FUNCTION: 0x004758C0 std::_Push_heap
template void std::_Push_heap(OnlineFeatures::Achievement**, int, int, OnlineFeatures::Achievement*, AchievementLess);
