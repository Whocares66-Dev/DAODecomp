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
// Keep the header's layout-only vector distinct from the MSVC container.
#define vector ObjectNodeLightReferenceVector
#include "Renderer/ObjectNodeLightReference.h"
#undef vector


namespace General { template<class T0> struct SafePointer; }
namespace General { template<> struct SafePointer<Renderer::ObjectNodeLightReference> { int d[2];   bool operator==(const SafePointer<Renderer::ObjectNodeLightReference>& o) const { return d[0] == o.d[0]; } bool operator<(const SafePointer<Renderer::ObjectNodeLightReference>& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004FDF20 std::vector<General::SafePointer<?>>::push_back
template class std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >;
