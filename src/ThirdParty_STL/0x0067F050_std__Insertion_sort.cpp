#include <algorithm>
class CCArea { public: struct CreatureTreeEntry { struct { int unk0; struct { char pad[0x124]; float y; } *unk4; } *unk0; }; };
struct CompareByY { bool operator()(const CCArea::CreatureTreeEntry& a, const CCArea::CreatureTreeEntry& b) const { return a.unk0->unk4->y < b.unk0->unk4->y; } };
// FUNCTION: 0x0067F050 std::_Insertion_sort<CCArea::CreatureTreeEntry*,CompareByY>
template void std::_Insertion_sort(CCArea::CreatureTreeEntry*, CCArea::CreatureTreeEntry*, CompareByY);
