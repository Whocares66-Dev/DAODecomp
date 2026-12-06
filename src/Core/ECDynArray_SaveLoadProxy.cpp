#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x006CE860
template <>
inline __declspec(noinline) void ECBase::ECDynArray<void *>::InsertAt(void *const &value, unsigned int index)
{
    if (index < InlineSize())
    {
        this->insert(this->begin() + index, value);
    }
    else
    {
        this->push_back(value);
    }
}
extern __declspec(selectany) void (ECBase::ECDynArray<void *>::*const g_emit_VoidPtr_InsertAt)(
    void *const &, unsigned int) = &ECBase::ECDynArray<void *>::InsertAt;
