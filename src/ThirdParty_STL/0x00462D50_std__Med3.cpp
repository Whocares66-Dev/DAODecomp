#include <algorithm>
namespace Renderer {
struct ObjectNodeLightReference { char pad[0x18]; void* light; };
struct LightList { static bool __cdecl LightBefore(void*, void*); };
}
namespace General {
template<class T> class SafePointer {
public:
 T* Get() const;
 bool operator<(const SafePointer& other) const { return Renderer::LightList::LightBefore(Get()->light, other.Get()->light); }
 SafePointer(const SafePointer&);
 SafePointer& operator=(const SafePointer&);
 ~SafePointer();
};
}
typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRef;
// FUNCTION: 0x00462D50 std::_Med3
 template void std::_Med3(LightRef*, LightRef*, LightRef*);
