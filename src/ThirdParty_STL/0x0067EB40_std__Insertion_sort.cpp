#include <algorithm>
class CCreature { public: char pad[0x120]; float x; };
class CCArea { public: struct CreatureTreeEntry { struct Node { int unk0; CCreature* creature; }; Node* node; }; };
struct CompareByX { bool operator()(const CCArea::CreatureTreeEntry& a, const CCArea::CreatureTreeEntry& b) const { return a.node->creature->x < b.node->creature->x; } };
// FUNCTION: 0x0067EB40 std::_Insertion_sort<CCArea::CreatureTreeEntry*,CompareByX>
template void std::_Insertion_sort(CCArea::CreatureTreeEntry*, CCArea::CreatureTreeEntry*, CompareByX);
