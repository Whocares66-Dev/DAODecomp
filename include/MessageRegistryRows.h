#pragma once
#include "MessageRegistry.h"
#include <vector>

typedef Messages::Private::MessageHandler RegistryHandler;

// The executable calls these VC8 vector operations out of line.
template <> std::vector<RegistryHandler *>::vector(size_type);
template <> __declspec(nothrow) void std::vector<RegistryHandler *>::_Tidy();
template <> void std::vector<RegistryHandler *>::resize(size_type);
template <> std::vector<std::vector<RegistryHandler *> >::vector(size_type);
template <>
void std::vector<std::vector<RegistryHandler *> >::push_back(
    const std::vector<RegistryHandler *> &);

// Each stored row is a native VC8 vector. GetSlot receives that vector in ECX.
typedef std::vector<RegistryHandler *> RegistrySlots;

class MessageRegistry::Row : public RegistrySlots {
public:
  static RegistryHandler **__thiscall GetSlot(RegistrySlots &slots,
                                              unsigned int index);
  static RegistryHandler **first(const RegistrySlots &slots) {
    return slots.*&Row::_Myfirst;
  }
  static RegistryHandler *&slotOrDefault(RegistrySlots &slots,
                                         unsigned int index) {
    if (index < slots.size())
      return slots[index];
    return s_defaultSlot;
  }
};

class MessageRegistry::Rows : public std::vector<RegistrySlots> {
public:
  explicit Rows(unsigned count) : std::vector<RegistrySlots>(count) {}
  RegistrySlots *first() const { return _Myfirst; }
  RegistrySlots &rowOrDefault(unsigned index) {
    if (index < size())
      return (*this)[index];
    return s_defaultRow;
  }
};

inline MessageRegistry::Rows &MessageRegistry::rows() {
  typedef char
      CheckStorage[sizeof(Rows) == sizeof(rowStorage) &&
                           __alignof(Rows) <= __alignof(MessageRegistry)
                       ? 1
                       : -1];
  return *reinterpret_cast<Rows *>(rowStorage);
}
