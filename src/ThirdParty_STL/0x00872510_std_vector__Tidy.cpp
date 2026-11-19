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

namespace D3DDriver { struct ShaderConstant { std::vector<int> v; int d[8];  ~ShaderConstant() {} bool operator==(const ShaderConstant& o) const { return d[0] == o.d[0]; } bool operator<(const ShaderConstant& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00872510 std::vector<D3DDriver::ShaderConstant>::_Tidy
template class std::vector<D3DDriver::ShaderConstant >;
