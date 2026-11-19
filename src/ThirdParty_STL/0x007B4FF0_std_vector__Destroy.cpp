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

namespace GUI { namespace HeadPreset { struct MaterialVector { std::vector<int> v; int d[1];  ~MaterialVector() {} bool operator==(const MaterialVector& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialVector& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x007B4FF0 std::vector<GUI::HeadPreset::MaterialVector>::_Destroy
template class std::vector<GUI::HeadPreset::MaterialVector >;
