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

namespace Renderer { struct ShaderParameter { virtual void vf() {}  ~ShaderParameter() {} bool operator==(const ShaderParameter& o) const { return true; } bool operator<(const ShaderParameter& o) const { return false; } };  }
// FUNCTION: 0x00459E70 std::vector<Renderer::ShaderParameter>::~vector
template class std::vector<Renderer::ShaderParameter >;
