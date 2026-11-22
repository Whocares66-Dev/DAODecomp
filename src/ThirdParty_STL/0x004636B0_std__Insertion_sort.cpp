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
 bool operator<(const SafePointer& other) const { return Renderer::LightList::LightBefore((void*)Get()->unk18, (void*)other.Get()->unk18); }
 SafePointer(const SafePointer&);
 SafePointer& operator=(const SafePointer&);
 ~SafePointer();
};
}
typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRef;
struct LightRefPred { int unk0; bool operator()(const LightRef& a, const LightRef& b) const { return Renderer::LightList::LightBefore((void*)a.Get()->unk18, (void*)b.Get()->unk18); } };
// FUNCTION: 0x004636B0 std::_Insertion_sort
template void std::_Insertion_sort(LightRef*, LightRef*, LightRefPred);
