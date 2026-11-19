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

namespace GameModePartyPicker { struct StageEntry { std::wstring w; int d[6];  ~StageEntry(); bool operator==(const StageEntry& o) const { return d[0] == o.d[0]; } bool operator<(const StageEntry& o) const { return d[0] < o.d[0]; } }; StageEntry::~StageEntry() {} }
// FUNCTION: 0x00768E60 std::vector<GameModePartyPicker::StageEntry>::_Destroy
template class std::vector<GameModePartyPicker::StageEntry >;
