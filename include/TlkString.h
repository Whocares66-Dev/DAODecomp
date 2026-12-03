#pragma once
// TlkString: the talk-table string an attribute holds
// (SmartData::Attribute<TlkString>, 0x34 bytes: the attribute's 0xC then the
// string). It is a LocString (sizeof 0x28) with nothing of its own.
#include "LocString.h"
#include "SmartData/Attribute.h"
class TlkString : public LocString
{
  public:
    __forceinline TlkString() : LocString()
    {
    }
    __forceinline TlkString(unsigned int id) : LocString(id)
    {
    }
};
typedef char TlkString_size_0x28[sizeof(TlkString) == 0x28 ? 1 : -1];

namespace SmartData
{
// Talk-table strings: the constructors can throw too (the string's copy
// allocates): CodexEntry::CodexEntry 0x006F2810 enters unwinding state 1
// (resRef built) before it calls Attribute<TlkString>::Attribute 0x005DDCD0,
// and ChanterEntry::ChanterEntry 0x006ECC40 marks its LocString temporary live
// before the same call.
template <template <class> class L, template <class> class S, class N>
class Attribute<TlkString, L, S, N> : public IAttribute, public L<TlkString>, public S<TlkString>, public N
{
  public:
    typedef TlkString T;
    // The value defaults to T(): ECDynArray<Attribute<TlkString>
    // >::resize(unsigned int) 0x006F12C0 builds its fill value with
    // Attribute<TlkString>::Attribute 0x005DDCD0 on a default TlkString
    // (LocString::LocString 0x004D1BD0).
    Attribute(const T & = T());
    Attribute(const LocString &);
    Attribute(const Attribute &);
    // 0x006ED4B0 (out of line: CCItem::CopyFrom 0x007589D0 assigns nameAttribute
    // and description through it)
    Attribute &operator=(const Attribute &);
    // out of line, the value by reference (folded at 0x00403C70: lea eax,
    // [ecx+0xC]): operator== 0x006F0C40 compares what it returns with
    // LocString::operator==
    const T &Get() const;
    T &GetRef()
    {
        return this->value;
    }
    T *GetValueAddress();
    // The GetText override in the slot list is 0x005DDE50.
    DAO_SMARTDATA_ATTRIBUTE_SLOTS
};
} // namespace SmartData
