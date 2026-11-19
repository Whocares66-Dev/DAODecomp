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

namespace CutscenePlayer { struct BindRecord { int d[19];   bool operator==(const BindRecord& o) const { return d[0] == o.d[0]; } bool operator<(const BindRecord& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x007E1000 std::vector<CutscenePlayer::BindRecord>::push_back
template class std::vector<CutscenePlayer::BindRecord >;
