extern "C" void __cdecl _invalid_parameter_noinfo();

#include <vector>
#include "ECBase/ECDynArray.h"
#include "CDataArrays.h"
#include "CScriptEvent.h"





class CGameEffect;

// FUNCTION: 0x0069D120
void CScriptEvent::SetEffect(unsigned int index, CGameEffect* effect)
{
    if (!attachedPointers)
        attachedPointers = new ECBase::ECDynArray<void*>(0);

    ECBase::ECDynArray<void*>* effects = attachedPointers;
    if (effects) {
        if (index >= effects->size())
            GrowEffectList(index + 1);

        // The first checked lookup accounts for the unused size calculation.
        (void)(*attachedPointers)[index];
        (*attachedPointers)[index] = effect;
    }
}
