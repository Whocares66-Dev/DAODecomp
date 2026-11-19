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

namespace D3DDriver { struct D3DStateChange { int d[4];  ~D3DStateChange() {} bool operator==(const D3DStateChange& o) const { return d[0] == o.d[0]; } bool operator<(const D3DStateChange& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0086E8E0 std::vector<D3DDriver::D3DStateChange>::resize
template class std::vector<D3DDriver::D3DStateChange >;
