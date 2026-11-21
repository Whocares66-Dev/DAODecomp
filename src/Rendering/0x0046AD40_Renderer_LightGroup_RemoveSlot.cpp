#include "Renderer/LightSlot.h"  // verified class header (tools/adopt.py)
namespace Renderer {

}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace ECBase {
template<class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int pos) {
        if (!(pos < size())) { _invalid_parameter_noinfo(); }
        return *(first + pos);
    }
    void RemoveAt(unsigned int index);
};
}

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
