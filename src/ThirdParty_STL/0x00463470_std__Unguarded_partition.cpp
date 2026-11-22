#include <algorithm>
#include "Renderer/ObjectNodeLightReference.h"  // verified class header (tools/adopt.py)
namespace Renderer {

struct LightList { __declspec(noinline) static bool __cdecl LightBefore(void* a, void* b) { LightList* x = (LightList*)a; LightList* y = (LightList*)b; if (x->unk194 == 1 && y->unk194 == 0) return true; if (x->unk194 != 0 || y->unk194 != 1) { if (x->unk197 < y->unk197) return true; if (x->unk197 <= y->unk197 && x->unk184 > y->unk184) return true; } return false; } char pad0[0x184]; float unk184; char pad1[0xc]; unsigned char unk194; char pad2[2]; unsigned char unk197; };
}
namespace General {
template<class T> class SafePointer {
public:
 T* ptr; int unk4;
 __declspec(noalias) __declspec(noinline) T* Get() const { return ptr; }
 bool operator<(const SafePointer& other) const { return Renderer::LightList::LightBefore(reinterpret_cast<void*>(Get()->unk18), reinterpret_cast<void*>(other.Get()->unk18)); }
 SafePointer(const SafePointer&);
 SafePointer& operator=(const SafePointer&);
 ~SafePointer();
};
}
typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRef;
struct LightRefPred { int unk0; bool operator()(const LightRef& a, const LightRef& b) const { return Renderer::LightList::LightBefore(reinterpret_cast<void*>(a.Get()->unk18), reinterpret_cast<void*>(b.Get()->unk18)); } };
// FUNCTION: 0x00463470 std::_Unguarded_partition
template std::pair<LightRef*, LightRef*> std::_Unguarded_partition(LightRef*, LightRef*, LightRefPred);




