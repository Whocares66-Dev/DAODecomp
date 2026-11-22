#include <algorithm>
#include "Renderer/ObjectNodeLightReference.h"  // verified class header (tools/adopt.py)
namespace Renderer {
struct LightList { static bool __cdecl LightBefore(void*, void*); };
}
namespace General {
template<class T> class SafePointer {
public:
 T* ptr; int unk4;
 T* Get() const;
 SafePointer(const SafePointer&);
 SafePointer& operator=(const SafePointer&);
 void Reset();
 ~SafePointer() { Reset(); }
};
}
typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRef;
struct LightRefPred {
 int unk0;
 bool operator()(const LightRef& a, const LightRef& b) const { return Renderer::LightList::LightBefore(reinterpret_cast<void*>(a.Get()->unk18), reinterpret_cast<void*>(b.Get()->unk18)); }
};
// FUNCTION: 0x00462DF0 std::_Adjust_heap
template void std::_Adjust_heap(LightRef*, int, int, LightRef, LightRefPred);
