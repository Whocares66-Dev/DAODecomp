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

namespace D3DDriver { struct ShaderMember { int d[7];   bool operator==(const ShaderMember& o) const { return d[0] == o.d[0]; } bool operator<(const ShaderMember& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00872380 std::vector<D3DDriver::ShaderMember>::operator=
template class std::vector<D3DDriver::ShaderMember >;
