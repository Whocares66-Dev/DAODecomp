#include <algorithm>
#include "Renderer/LightSlot.h"
namespace Renderer {
struct LightData { char pad[0x18]; void* light; };
class LightList { public: static bool __cdecl LightBefore(void*, void*); };
}
namespace Stub { Renderer::LightData* __fastcall GetDword_0x0(const General::SafePointer<Renderer::ObjectNodeLightReference>* ref); }
struct LightSlotPred {
    bool operator()(Renderer::LightSlot* a, Renderer::LightSlot* b) const {
        return Renderer::LightList::LightBefore(Stub::GetDword_0x0(&a->light)->light, Stub::GetDword_0x0(&b->light)->light);
    }
};
// FUNCTION: 0x0046A7D0 std::_Adjust_heap
template void std::_Adjust_heap(Renderer::LightSlot**, int, int, Renderer::LightSlot*, LightSlotPred);


