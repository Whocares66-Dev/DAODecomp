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

namespace GUI { namespace HeadPreset { struct Texture { std::vector<int> v; int d[17]; ~Texture() {} bool operator==(const Texture& o) const { return d[0] == o.d[0]; } bool operator<(const Texture& o) const { return d[0] < o.d[0]; } }; } }
// FUNCTION: 0x007B50B0 std::vector<GUI::HeadPreset::Texture>::_Ufill
template class std::vector<GUI::HeadPreset::Texture>;



