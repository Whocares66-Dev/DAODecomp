#include <algorithm>
namespace Renderer {
struct LightData { int pad[6]; void* light; };
class LightSlot { public: LightData* unk0; __declspec(noinline) LightData* Get() { return unk0; } };
class LightList { public: static bool __cdecl LightBefore(void*, void*); };
}
struct LightSlotPred {
    bool operator()(Renderer::LightSlot* a, Renderer::LightSlot* b) const {
        return Renderer::LightList::LightBefore(a->Get()->light, b->Get()->light);
    }
};
// FUNCTION: 0x0046A860 std::_Unguarded_partition
template std::pair<Renderer::LightSlot**, Renderer::LightSlot**> std::_Unguarded_partition(Renderer::LightSlot**, Renderer::LightSlot**, LightSlotPred);
