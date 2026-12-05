#pragma once
#include "MessageRegistry.h"
#include "ECBase/ECDynArray.h"
#include <vector>

typedef Messages::Private::MessageHandler RegistryHandler;

// The executable calls this VC8 vector operation out of line.
template <> void std::vector<RegistryHandler *>::resize(size_type);

// Each stored row is an engine dynamic array of handler pointers. GetSlot receives that array in ECX.
typedef ECBase::ECDynArray<RegistryHandler *> RegistrySlots;

class MessageRegistry::Row : public RegistrySlots
{
  public:
    static RegistryHandler **__thiscall GetSlot(RegistrySlots &slots, unsigned int index);
    static RegistryHandler **first(const RegistrySlots &slots)
    {
        return slots.*&Row::_Myfirst;
    }
    static RegistryHandler *&slotOrDefault(RegistrySlots &slots, unsigned int index)
    {
        if (index < slots.size())
            return static_cast<std::vector<RegistryHandler *> &>(slots)[index];
        return s_defaultSlot;
    }
};

class MessageRegistry::Rows : public ECBase::ECDynArray<RegistrySlots>
{
  public:
    explicit Rows(unsigned count) : ECBase::ECDynArray<RegistrySlots>(count)
    {
    }
    RegistrySlots *first() const
    {
        return _Myfirst;
    }
    RegistrySlots &rowOrDefault(unsigned index)
    {
        if (index < size())
            return static_cast<std::vector<RegistrySlots> &>(*this)[index];
        return s_defaultRow;
    }
};

inline MessageRegistry::Rows &MessageRegistry::rows()
{
    return reinterpret_cast<Rows &>(rowVector);
}
