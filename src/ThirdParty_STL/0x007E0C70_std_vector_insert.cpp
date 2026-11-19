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
// FUNCTION: 0x007E0C70 std::vector<CutscenePlayer::BindRecord>::insert
template class std::vector<CutscenePlayer::BindRecord >;
