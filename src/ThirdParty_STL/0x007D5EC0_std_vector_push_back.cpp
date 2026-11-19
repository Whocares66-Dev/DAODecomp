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

namespace EC { namespace Cutscene { namespace Actor { struct ClipRecord { int d[17];   bool operator==(const ClipRecord& o) const { return d[0] == o.d[0]; } bool operator<(const ClipRecord& o) const { return d[0] < o.d[0]; } };  } } }
// FUNCTION: 0x007D5EC0 std::vector<EC::Cutscene::Actor::ClipRecord>::push_back
template class std::vector<EC::Cutscene::Actor::ClipRecord >;
