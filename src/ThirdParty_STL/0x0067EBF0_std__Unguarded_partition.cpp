#include <algorithm>
struct CCreature { char pad0[0x124]; float y; };
struct CCArea { struct CreatureTreeEntry { int unk0; CCreature* creature; }; };
struct CompareByY { bool operator()(const CCArea::CreatureTreeEntry* a, const CCArea::CreatureTreeEntry* b) const { return a->creature->y < b->creature->y; } };
// FUNCTION: 0x0067EBF0 std::_Unguarded_partition
 template std::pair<CCArea::CreatureTreeEntry**, CCArea::CreatureTreeEntry**> std::_Unguarded_partition(CCArea::CreatureTreeEntry**, CCArea::CreatureTreeEntry**, CompareByY);
