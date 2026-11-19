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

namespace Renderer { struct ObjectNodeLightReference { int a; }; }
namespace General { template<class T0> struct SafePointer; }
namespace General { template<> struct SafePointer<Renderer::ObjectNodeLightReference> { virtual void vf() {}  ~SafePointer() {} bool operator==(const SafePointer<Renderer::ObjectNodeLightReference>& o) const { return true; } bool operator<(const SafePointer<Renderer::ObjectNodeLightReference>& o) const { return false; } };  }
// FUNCTION: 0x00462D10 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference>>::~vector
template class std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >;
