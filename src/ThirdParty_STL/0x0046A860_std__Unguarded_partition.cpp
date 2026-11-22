#include <algorithm>
#include "Renderer/LightSlot.h"  // verified class header (tools/adopt.py)
namespace Renderer {
struct LightData { int pad[6]; void* light; };
inline __declspec(noinline) LightData* __fastcall GetLightReference(const LightSlot& slot) { return reinterpret_cast<LightData*>(slot.light.unk0); }
class LightList { public: static bool __cdecl LightBefore(void*, void*); };
}
struct LightSlotPred {
    bool operator()(Renderer::LightSlot* a, Renderer::LightSlot* b) const {
        return Renderer::LightList::LightBefore(Renderer::GetLightReference(*a)->light, Renderer::GetLightReference(*b)->light);
    }
};
// FUNCTION: 0x0046A860 std::_Unguarded_partition
template std::pair<Renderer::LightSlot**, Renderer::LightSlot**> std::_Unguarded_partition(Renderer::LightSlot**, Renderer::LightSlot**, LightSlotPred);













