#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x0071D580
template <> inline __declspec(noinline) void ECBase::ECDynArray<void *>::SwapRemoveAt(unsigned int index)
{
    if (RawFirst() && index < InlineSize())
    {
        void *&last = *(end() - 1);
        *(begin() + index) = last;
        resize(InlineSize() - 1, 0);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<void *>::*const g_emit_VoidPtr_SwapRemoveAt)(unsigned int) =
    &ECBase::ECDynArray<void *>::SwapRemoveAt;
