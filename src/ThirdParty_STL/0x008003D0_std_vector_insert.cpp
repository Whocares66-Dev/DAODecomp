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

namespace GUI { namespace HeadPreset { struct MaterialVector { int d[19];   bool operator==(const MaterialVector& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialVector& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x008003D0 std::vector<GUI::HeadPreset::MaterialVector>::insert
template class std::vector<GUI::HeadPreset::MaterialVector >;
