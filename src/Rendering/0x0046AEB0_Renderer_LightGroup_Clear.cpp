// Candidate for 0x0046AEB0 Renderer::LightGroup::Clear.
#include <vector>
#include "Renderer/LightSlot.h"  // verified class header (tools/adopt.py)

namespace Renderer {


class LightGroup {
public:
    std::vector<void*> indices;
    void Clear(unsigned char freeStorage);
};
}

// FUNCTION: 0x0046AEB0
void Renderer::LightGroup::Clear(unsigned char freeStorage)
{
    unsigned int count = (unsigned int)indices.size();
    for (unsigned int i = 0; i < count; ++i) {
        Renderer::LightSlot* slot = (Renderer::LightSlot*)indices[i];
        if (slot != 0) {
            slot->~LightSlot();
            operator delete(slot);
        }
    }
    if (freeStorage != 0) {
        indices.clear();
        std::vector<void*>().swap(indices);
    } else {
        indices.resize(0, 0);
    }
}
