#pragma once
// Renderer::LightGroup: the lights one LightState keeps for one list (dynamic,
// static, probe, ambient), as pointers to LightSlot (fade state per light). No
// RTTI, no virtual function.
//
// Size 0x10, proven three ways:
// - LightState::LightState 0x0046B94C constructs four groups in place at +0x00,
// +0x10, +0x20 and +0x30
//   (call 0x0046AFD0 on this, [esi+0x10], [esi+0x20], [esi+0x30]; structs.csv
//   LightState.dynamicGroup..ambientGroup);
// - the constructor 0x0046AFD0 is `push 0; call 0x0040D610` on this,
// ECDynArray<unsigned int>'s constructor (the engine's
//   4-byte-element array, 0x10 bytes: an allocator word, begin, end, capacity);
// - the destructor 0x0046AFF0 calls ClearKeepStorage 0x0046AFE0 and then
// std::vector<void*>::_Tidy 0x0046C760 on this. The elements are LightSlot*
// (LightSlot, 0x14 bytes: `push 0x14` before operator new at 0x0046B174 in
// AddLight, then the slot's constructor 0x0046B0E0).
#include "ECBase/ECDynArray.h"
#include "General/SafePointer.h"

namespace Renderer
{
class LightSlot;
class ObjectNodeLightReference;
} // namespace Renderer
extern Renderer::LightSlot *g_defaultLightSlot; // the slot pointer operator[] returns
                                                // for an index past the end

namespace Renderer
{
class LightGroup
{
  public:
    LightGroup();                          // 0x0046AFD0
    ~LightGroup();                         // 0x0046AFF0
    LightSlot *SlotAt(unsigned int index); // 0x00462320, ret 4: the slot, or the
                                           // default when out of range
    void RemoveSlot(unsigned int index);   // 0x0046AD40, ret 4
    int AdvanceFades(unsigned char force); // 0x0046AD90, ret 4: the number of slots removed
    void Sort();                           // 0x0046AE60
    void Clear(unsigned char freeStorage); // 0x0046AEB0, ret 4
    void ClearKeepStorage();               // 0x0046AFE0
    // 0x0046B150, ret 0xC: operator new(0x14) and the LightSlot constructor
    // 0x0046B0E0 with (light, chosen, fade), then push_back
    void AddLight(const General::SafePointer<ObjectNodeLightReference> &light, bool chosen, bool fade);

    __forceinline unsigned size() const
    {
        return slots.size();
    }
    __forceinline LightSlot *&operator[](unsigned i)
    {
        if (size() > i)
        {
            return slots.ElementAt(i);
        }
        return g_defaultLightSlot;
    }

    ECBase::ECDynArray<LightSlot *> slots; // +0x00
};
typedef char LightGroup_size[sizeof(LightGroup) == 0x10 ? 1 : -1];
} // namespace Renderer
