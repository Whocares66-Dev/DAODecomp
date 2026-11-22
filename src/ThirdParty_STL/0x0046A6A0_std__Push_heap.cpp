#include <algorithm>
#include "Renderer/LightSlot.h"
#include "Renderer/ObjectNodeLightReference.h"
namespace Renderer {
class LightList { public: static bool __cdecl LightBefore(void*, void*); };
}
Renderer::ObjectNodeLightReference* __fastcall GetLightReference(const General::SafePointer<Renderer::ObjectNodeLightReference>* ref);
struct LightSlotPred {
    bool operator()(Renderer::LightSlot* a, Renderer::LightSlot* b) const {
        return Renderer::LightList::LightBefore(reinterpret_cast<void*>(GetLightReference(&a->light)->unk18), reinterpret_cast<void*>(GetLightReference(&b->light)->unk18));
    }
};
// FUNCTION: 0x0046A6A0 std::_Push_heap
 template void std::_Push_heap(Renderer::LightSlot**, int, int, Renderer::LightSlot*, LightSlotPred);

