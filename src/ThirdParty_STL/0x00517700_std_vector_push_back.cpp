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
// Keep the header's layout-only vector separate from the VC8 STL template.
#define vector ObjectNodeLightReference_vector
#include "Renderer/ObjectNodeLightReference.h"  // verified class header (tools/adopt.py)
#undef vector


namespace General { template<class T0> struct SafePointer; }
namespace General { template<> struct SafePointer<Renderer::ObjectNodeLightReference> { int d[2];   bool operator==(const SafePointer<Renderer::ObjectNodeLightReference>& o) const { return d[0] == o.d[0]; } bool operator<(const SafePointer<Renderer::ObjectNodeLightReference>& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00517700 std::vector<?>::push_back
template class std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >;

