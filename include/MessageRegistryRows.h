#pragma once
#include "MessageRegistry.h"
#include "ECBase/ECDynArray.h"
#include <vector>

typedef Messages::Private::MessageHandler RegistryHandler;

// Each stored row is an ECBase::ECDynArray<MessageHandler *>. GetSlot receives that array in ECX.
typedef ECBase::ECDynArray<RegistryHandler *> RegistrySlots;

class MessageRegistry::Row : public RegistrySlots
{
  public:
    Row() : RegistrySlots(0)
    {
    }
    static RegistryHandler **__thiscall GetSlot(RegistrySlots &slots, unsigned int index);
    static RegistryHandler **first(const RegistrySlots &slots)
    {
        return slots.RawFirst();
    }
    static RegistryHandler *&slotOrDefault(RegistrySlots &slots, unsigned int index)
    {
        if (index < slots.size())
            return slots.ElementAt(index);
        return s_defaultSlot;
    }
};

inline RegistrySlots &MessageRegistry::rowOrDefault(unsigned int index)
{
    if (index < rowVector.size())
        return rowVector.ElementAt(index);
    return s_defaultRow;
}
