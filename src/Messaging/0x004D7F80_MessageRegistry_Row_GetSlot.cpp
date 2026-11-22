#include "MessageRegistry.h"

// FUNCTION: 0x004D7F80
unsigned int* MessageRegistry::Row::GetSlot(unsigned int index)
{
    if (index < slots.size())
        return &slots[index];
    return reinterpret_cast<unsigned int*>(&MessageRegistry::s_defaultSlot);
}
