#include <algorithm>
namespace Renderer {
struct LightData { char pad[0x18]; void* light; };
class LightSlot { public: LightData* Get(); };
class LightList { public: static bool __cdecl LightBefore(void*, void*); };
}
struct LightSlotPred {
    bool operator()(Renderer::LightSlot* a, Renderer::LightSlot* b) const {
        return Renderer::LightList::LightBefore(a->Get()->light, b->Get()->light);
    }
};
// FUNCTION: 0x0046A7D0 std::_Adjust_heap
template void std::_Adjust_heap(Renderer::LightSlot**, int, int, Renderer::LightSlot*, LightSlotPred);
