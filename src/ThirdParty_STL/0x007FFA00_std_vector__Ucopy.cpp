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

namespace GUI { namespace HeadPreset { struct MaterialVector { int d[4];   bool operator==(const MaterialVector& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialVector& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x007FFA00 std::vector<GUI::HeadPreset::MaterialVector>::_Ucopy
template class std::vector<GUI::HeadPreset::MaterialVector >;
