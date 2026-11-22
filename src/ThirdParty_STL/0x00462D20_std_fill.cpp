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
// Keep the verified header's layout-only vector separate from the VC8 STL.
#define std ObjectNodeLightReferenceHeaderStd
#include "Renderer/ObjectNodeLightReference.h"
#undef std


namespace General { template<class T0> struct SafePointer; }
namespace General { template<> struct SafePointer<Renderer::ObjectNodeLightReference> { int d[2];  SafePointer<Renderer::ObjectNodeLightReference>& operator=(const SafePointer<Renderer::ObjectNodeLightReference>&); bool operator==(const SafePointer<Renderer::ObjectNodeLightReference>& o) const { return d[0] == o.d[0]; } bool operator<(const SafePointer<Renderer::ObjectNodeLightReference>& o) const { return d[0] < o.d[0]; } }; SafePointer<Renderer::ObjectNodeLightReference>& SafePointer<Renderer::ObjectNodeLightReference>::operator=(const SafePointer<Renderer::ObjectNodeLightReference>& o) { d[0] = o.d[0]; d[1] = o.d[1]; return *this; } }
// FUNCTION: 0x00462D20 std::fill<General::SafePointer<Renderer::ObjectNodeLightReference>*>
void* g_0_0 = (void*)(void(*)(General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference>*,const General::SafePointer<Renderer::ObjectNodeLightReference>&))&std::fill<General::SafePointer<Renderer::ObjectNodeLightReference>*,General::SafePointer<Renderer::ObjectNodeLightReference> >;
