extern "C" void __cdecl _invalid_parameter_noinfo(void);
#include <vector>


extern void* DAT_00C1EF24;

static inline void*& NullSlot() { return DAT_00C1EF24; }

namespace Renderer {
class LightGroup {
public:
    void* SlotAt(unsigned int index);
    std::vector<void*> indices;
};
}

// FUNCTION: 0x00462320
void* Renderer::LightGroup::SlotAt(unsigned int index)
{
    void** p;
    if (index < indices.size())
        p = &indices[index];
    else
        p = &NullSlot();
    return *p;
}
