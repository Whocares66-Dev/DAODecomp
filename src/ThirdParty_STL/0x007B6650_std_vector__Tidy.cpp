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
namespace GUI { namespace HeadPreset { struct Texture { std::vector<int> v; int d[4]; ~Texture() {} bool operator==(const Texture& o) const { return d[0] == o.d[0]; } bool operator<(const Texture& o) const { return d[0] < o.d[0]; } }; } }
// FUNCTION: 0x007B6650 std::vector<GUI::HeadPreset::Texture>::_Tidy
template class std::vector<GUI::HeadPreset::Texture>;
