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

namespace D3DDriver { struct ShaderConstant { std::wstring w; int d[4];  ~ShaderConstant() {} bool operator==(const ShaderConstant& o) const { return d[0] == o.d[0]; } bool operator<(const ShaderConstant& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00872640 std::vector<D3DDriver::ShaderConstant>::erase
template class std::vector<D3DDriver::ShaderConstant >;
