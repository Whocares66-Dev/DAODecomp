#include <algorithm>
#include "Renderer/LightSlot.h"  // verified class header (tools/adopt.py)
namespace Renderer {
struct LightData { char pad[0x18]; void* light; };
class LightList { public: static bool __cdecl LightBefore(void*, void*); };
}
class Stub {
public:
    Renderer::LightData* GetDword_0x0();
};
struct LightSlotPred {
    bool operator()(Renderer::LightSlot* a, Renderer::LightSlot* b) const {
        return Renderer::LightList::LightBefore(
            reinterpret_cast<Stub*>(&a->light)->GetDword_0x0()->light,
            reinterpret_cast<Stub*>(&b->light)->GetDword_0x0()->light);
    }
};
// FUNCTION: 0x0046AAA0 std::_Insertion_sort
template void std::_Insertion_sort(Renderer::LightSlot**, Renderer::LightSlot**, LightSlotPred);
