#include <algorithm>
class CCreature { public: char pad0[0x120]; float unk120; };
class CCArea { public: struct CreatureTreeEntry { int unk0; CCreature* unk4; }; };
struct CompareByX { bool operator()(CCArea::CreatureTreeEntry* a, CCArea::CreatureTreeEntry* b) const { return a->unk4->unk120 < b->unk4->unk120; } };
// FUNCTION: 0x0067E6E0 std::_Unguarded_partition
 template std::pair<CCArea::CreatureTreeEntry**, CCArea::CreatureTreeEntry**> std::_Unguarded_partition(CCArea::CreatureTreeEntry**, CCArea::CreatureTreeEntry**, CompareByX);
