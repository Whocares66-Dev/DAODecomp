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

namespace D3DDriver { struct ShaderConstant { int d[4];   bool operator==(const ShaderConstant& o) const { return d[0] == o.d[0]; } bool operator<(const ShaderConstant& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x008727F0 std::vector<D3DDriver::ShaderConstant>::_Ucopy
template class std::vector<D3DDriver::ShaderConstant >;
