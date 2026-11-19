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

namespace GUI { namespace GUIPaperdoll { struct TattooEntry { int d[8];   bool operator==(const TattooEntry& o) const { return d[0] == o.d[0]; } bool operator<(const TattooEntry& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x008009F0 std::vector<GUI::GUIPaperdoll::TattooEntry>::push_back
template class std::vector<GUI::GUIPaperdoll::TattooEntry >;
