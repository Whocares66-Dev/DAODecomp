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

namespace D3DDriver { struct ShaderParameter { std::vector<int> v; int d[7];  ~ShaderParameter() {} bool operator==(const ShaderParameter& o) const { return d[0] == o.d[0]; } bool operator<(const ShaderParameter& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x008728D0 std::vector<D3DDriver::ShaderParameter>::_Destroy
template class std::vector<D3DDriver::ShaderParameter >;
