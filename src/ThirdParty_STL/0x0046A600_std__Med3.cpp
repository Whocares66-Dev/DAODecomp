#include <algorithm>
#include "Renderer/LightSlot.h"
#include "Renderer/ObjectNodeLightReference.h"  // verified class header (tools/adopt.py)
namespace Renderer {

class LightList { public: static bool __cdecl LightBefore(void*, void*); };
}

// The shared getter reads the pointer stored at the start of a SafePointer.
Renderer::ObjectNodeLightReference* __fastcall GetLightReference(
    const General::SafePointer<Renderer::ObjectNodeLightReference>& ref);

struct LightSlotPred {
    bool operator()(Renderer::LightSlot* a, Renderer::LightSlot* b) const {
        return Renderer::LightList::LightBefore(reinterpret_cast<void*>(GetLightReference(a->light)->unk18), reinterpret_cast<void*>(GetLightReference(b->light)->unk18));
    }
};
// FUNCTION: 0x0046A600 std::_Med3
template void std::_Med3(Renderer::LightSlot**, Renderer::LightSlot**, Renderer::LightSlot**, LightSlotPred);
