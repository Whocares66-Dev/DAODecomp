#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "DADM/PacketBuffer.h"

// FUNCTION: 0x004A6790
template <> void ECBase::ECDynArray<DADM::MessageEntry *>::Clear(bool release)
{
    unsigned int count = size();
    for (unsigned int i = 0; i < count; ++i)
    {
        delete ElementAt(i);
    }
    if (release)
    {
        erase(begin(), end());
        std::vector<DADM::MessageEntry *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
