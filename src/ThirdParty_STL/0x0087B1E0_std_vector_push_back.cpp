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

namespace D3DDriver { struct ShaderConstant { int d[11];   bool operator==(const ShaderConstant& o) const { return d[0] == o.d[0]; } bool operator<(const ShaderConstant& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0087B1E0 std::vector<D3DDriver::ShaderConstant>::push_back
template class std::vector<D3DDriver::ShaderConstant >;
