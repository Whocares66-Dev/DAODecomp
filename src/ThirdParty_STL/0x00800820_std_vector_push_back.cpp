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

namespace GUI { namespace HeadPreset { struct MaterialValue { int d[16];   bool operator==(const MaterialValue& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialValue& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x00800820 std::vector<GUI::HeadPreset::MaterialValue>::push_back
template class std::vector<GUI::HeadPreset::MaterialValue >;
