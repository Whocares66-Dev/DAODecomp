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
// FUNCTION: 0x0076ACB0 std::vector<GameModePartyPicker::StageEntry>::push_back
template class std::vector<GameModePartyPicker::StageEntry >;
