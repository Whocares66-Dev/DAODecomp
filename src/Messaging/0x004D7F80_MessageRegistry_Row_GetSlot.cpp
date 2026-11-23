#include "MessageRegistryRows.h"

// FUNCTION: 0x004D7F80
Messages::Private::MessageHandler** __thiscall MessageRegistry::Row::GetSlot(RegistrySlots& slots, unsigned int index)
{
    if (index < slots.size())
        return &slots[index];
    return &MessageRegistry::s_defaultSlot;
}
