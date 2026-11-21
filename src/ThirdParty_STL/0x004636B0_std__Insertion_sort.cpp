#include <algorithm>
namespace Renderer {
struct ObjectNodeLightReference { char pad[0x18]; void* light; };
struct LightList { static bool __cdecl LightBefore(void*, void*); };
}
namespace General {
template<class T> class SafePointer {
public:
 T* ptr; int unk4;
 T* Get() const;
 bool operator<(const SafePointer& other) const { return Renderer::LightList::LightBefore(Get()->light, other.Get()->light); }
 SafePointer(const SafePointer&);
 SafePointer& operator=(const SafePointer&);
 ~SafePointer();
};
}
typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRef;
struct LightRefPred { int unk0; bool operator()(const LightRef& a, const LightRef& b) const { return Renderer::LightList::LightBefore(a.Get()->light, b.Get()->light); } };
// FUNCTION: 0x004636B0 std::_Insertion_sort
template void std::_Insertion_sort(LightRef*, LightRef*, LightRefPred);
