#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace GameModePartyPicker { struct StageEntry { int d[13];   bool operator==(const StageEntry& o) const { return d[0] == o.d[0]; } bool operator<(const StageEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00766730 std::fill<GameModePartyPicker::StageEntry*>
void* g_0_0 = (void*)(void(*)(GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry*,const GameModePartyPicker::StageEntry&))&std::fill<GameModePartyPicker::StageEntry*,GameModePartyPicker::StageEntry >;
