#include <algorithm>
namespace Renderer { class ObjectNodeLightReference; }
namespace General { template<class T> class SafePointer { public: T* ptr; void* unk4; SafePointer(const SafePointer&); SafePointer& operator=(const SafePointer&); ~SafePointer(); }; }
namespace Renderer { class LightList { public: struct LightBefore { int unk0; bool operator()(const General::SafePointer<ObjectNodeLightReference>&, const General::SafePointer<ObjectNodeLightReference>&) const; }; }; }
typedef General::SafePointer<Renderer::ObjectNodeLightReference> Element;
// FUNCTION: 0x00463B40 std::_Sort<General::SafePointer<Renderer::ObjectNodeLightReference>*,int,Renderer::LightList::LightBefore>
template void std::_Sort(Element*, Element*, int, Renderer::LightList::LightBefore);
