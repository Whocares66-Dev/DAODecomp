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

namespace GUI { namespace HeadPreset { struct MaterialValue { std::vector<int> v; int d[1];  ~MaterialValue() {} bool operator==(const MaterialValue& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialValue& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x007B4FD0 std::vector<GUI::HeadPreset::MaterialValue>::_Destroy
template class std::vector<GUI::HeadPreset::MaterialValue >;
