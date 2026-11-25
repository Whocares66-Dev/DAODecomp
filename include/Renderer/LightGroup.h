#pragma once
#include <vector>
#include <stddef.h>

namespace Renderer {
// A list of lights (indices into the light manager's slots) with per-slot fade state; members proven up to +0x10.
class LightGroup {
public:
    LightGroup();  // 0x0046AFD0
    ~LightGroup();  // 0x0046AFF0
    void AddLight(void* choice, bool chosen, bool fade);  // 0x0046B150
    int AdvanceFades(unsigned char force);  // 0x0046AD90
    void Clear(unsigned char freeStorage);  // 0x0046AEB0
    void ClearKeepStorage();  // 0x0046AFE0
    void RemoveSlot(unsigned int index);  // 0x0046AD40
    void* SlotAt(unsigned int index);  // 0x00462320
    void Sort();  // 0x0046AE60

    std::vector<void*> indices;  // +0x0
};
typedef char chk_LightGroup_size[sizeof(LightGroup) == 0x10 ? 1 : -1];
}
