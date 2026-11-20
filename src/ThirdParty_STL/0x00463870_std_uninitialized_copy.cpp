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
namespace General { template<class T> struct SafePointer; }
namespace General { template<> struct SafePointer<Renderer::ObjectNodeLightReference> { int d[2]; SafePointer& operator=(const SafePointer&); bool operator==(const SafePointer& o) const { return d[0]==o.d[0]; } bool operator<(const SafePointer& o) const { return d[0]<o.d[0]; } }; SafePointer<Renderer::ObjectNodeLightReference>& SafePointer<Renderer::ObjectNodeLightReference>::operator=(const SafePointer& o) { d[0]=o.d[0]; d[1]=o.d[1]; return *this; } }
typedef General::SafePointer<Renderer::ObjectNodeLightReference> Elem;
// FUNCTION: 0x00463870 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >::_Ucopy
template class std::vector<Elem>;

