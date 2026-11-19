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

namespace Renderer { struct ShaderParameter { int d[16];   bool operator==(const ShaderParameter& o) const { return d[0] == o.d[0]; } bool operator<(const ShaderParameter& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0045A320 std::vector<Renderer::ShaderParameter>::push_back
template class std::vector<Renderer::ShaderParameter >;
