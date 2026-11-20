#include <algorithm>
#include <functional>
class GameModePartyPicker { public: struct StageEntry { int data[13]; ~StageEntry(); bool operator<(const StageEntry&) const; }; };
// FUNCTION: 0x00768770 std::_Make_heap
template void std::_Make_heap(GameModePartyPicker::StageEntry*, GameModePartyPicker::StageEntry*, std::less<GameModePartyPicker::StageEntry>, int*, GameModePartyPicker::StageEntry*);
