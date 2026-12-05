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

class MessageRegistry::Rows : public std::vector<RegistrySlots>
{
  public:
    explicit Rows(unsigned count) : std::vector<RegistrySlots>(count)
    {
    }
    RegistrySlots *first() const
    {
        return _Myfirst;
    }
    RegistrySlots &rowOrDefault(unsigned index)
    {
        if (index < size())
            return (*this)[index];
        return s_defaultRow;
    }
};

inline MessageRegistry::Rows &MessageRegistry::rows()
{
    return reinterpret_cast<Rows &>(rowVector);
}
