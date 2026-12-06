#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "GUI/HeadPreset.h"

// FUNCTION: 0x00807AE0
template <>
inline __declspec(noinline) void ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}
extern
    __declspec(selectany) void (ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::*const g_emit_ModelWeight_RemoveAt)(
        unsigned int) = &ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::RemoveAt;
