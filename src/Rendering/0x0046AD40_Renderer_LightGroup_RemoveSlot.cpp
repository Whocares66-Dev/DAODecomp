#include "Renderer/LightSlot.h"  // verified class header (tools/adopt.py)
namespace Renderer {

}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

#include "ECBase/ECDynArray.h"


extern Renderer::LightSlot* DAT_00C1EF24;

void operator delete(void* p);

namespace Renderer {
class LightGroup : public ECBase::ECDynArray<unsigned int> {
public:
    void RemoveSlot(unsigned int index);
};
}

// FUNCTION: 0x0046AD40
void Renderer::LightGroup::RemoveSlot(unsigned int index)
{
    Renderer::LightSlot* slot;
    Renderer::LightSlot** p;
    if (index < size())
        p = (Renderer::LightSlot**)&(*this)[index];
    else
        p = &DAT_00C1EF24;
    slot = *p;
    if (slot != 0) {
        slot->~LightSlot();
        operator delete(slot);
    }
    RemoveAt(index);
}
