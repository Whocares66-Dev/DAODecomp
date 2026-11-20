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
namespace Graphics { struct MaterialSamplerState { std::vector<int> v; int d[13]; ~MaterialSamplerState() {} bool operator==(const MaterialSamplerState& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialSamplerState& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x004FB030 std::vector<Graphics::MaterialSamplerState>::_Tidy
template class std::vector<Graphics::MaterialSamplerState>;
