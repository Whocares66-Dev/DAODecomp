#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x005567E0
template <> inline __declspec(noinline) void ECBase::ECDynArray<float>::Clear(bool release)
{
    if (release)
    {
        erase(begin(), end());
        std::vector<float>().swap(*this);
        return;
    }
    if (!empty())
    {
        resize(0);
    }
}

extern __declspec(selectany) void (ECBase::ECDynArray<float>::*const g_emit_Float_Clear)(bool) =
    &ECBase::ECDynArray<float>::Clear;
