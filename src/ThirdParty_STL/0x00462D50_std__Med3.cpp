#include <algorithm>
#include "Renderer/ObjectNodeLightReference.h"  // verified class header (tools/adopt.py)
namespace Renderer {
struct LightList { static bool __cdecl LightBefore(void*, void*); };
}
namespace General {
template<class T> class SafePointer {
public:
 T* Get() const;
 bool operator<(const SafePointer& other) const { return Renderer::LightList::LightBefore((void*)Get()->unk18, (void*)other.Get()->unk18); }
 SafePointer(const SafePointer&);
 SafePointer& operator=(const SafePointer&);
 ~SafePointer();
};
}
typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRef;
// FUNCTION: 0x00462D50 std::_Med3
 template void std::_Med3(LightRef*, LightRef*, LightRef*);
