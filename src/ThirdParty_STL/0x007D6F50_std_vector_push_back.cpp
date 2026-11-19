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

namespace EC { namespace Cutscene { namespace Actor { struct BlendGadRecord { int d[9];   bool operator==(const BlendGadRecord& o) const { return d[0] == o.d[0]; } bool operator<(const BlendGadRecord& o) const { return d[0] < o.d[0]; } };  } } }
// FUNCTION: 0x007D6F50 std::vector<EC::Cutscene::Actor::BlendGadRecord>::push_back
template class std::vector<EC::Cutscene::Actor::BlendGadRecord >;
