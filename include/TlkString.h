#pragma once
// TlkString: the talk-table string an attribute holds
// (SmartData::Attribute<TlkString>, 0x34 bytes: the attribute's 0xC then the
// string). It adds no data to LocString (sizeof 0x28).
#include "LocString.h"
#include "SmartData/Attribute.h"

namespace Gff4
{
class Block;
}

class TlkString : public LocString
{
  public:
    static LocString ReadFromStruct(Gff4::Block *reader, unsigned int offset); // 0x0062ED60

    __forceinline TlkString() : LocString()
    {
    }
    __forceinline TlkString(unsigned int id) : LocString(id)
    {
    }
};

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
    Attribute(const LocString & = LocString());
    Attribute(const Attribute &);
    // 0x006ED4B0 (out of line: CCItem::CopyFrom 0x007589D0 assigns nameAttribute
    // and description through it)
    Attribute &operator=(const Attribute &);
    // out of line, the value by reference (folded at 0x00403C70: lea eax,
    // [ecx+0xC]): operator== 0x006F0C40 compares what it returns with
    // LocString::operator==
    const T &Get() const;
    T &GetRef();
    T *GetValueAddress();
    // The GetText override in the slot list is 0x005DDE50.
    DAO_SMARTDATA_ATTRIBUTE_SLOTS
};

template <template <class> class L, template <class> class S, class N>
Attribute<TlkString, L, S, N>::Attribute(const LocString &val) : S<TlkString>(static_cast<const TlkString &>(val))
{
}

template <template <class> class L, template <class> class S, class N>
Attribute<TlkString, L, S, N>::Attribute(const Attribute &other) : S<TlkString>(other.value)
{
}

template <template <class> class L, template <class> class S, class N>
inline Attribute<TlkString, L, S, N> &Attribute<TlkString, L, S, N>::operator=(const Attribute &other)
{
    const S<TlkString> *storage = &other;
    storage->value.CopyTo(&this->value);
    const N *notification = &other;
    this->observers = notification->observers;
    return *this;
}

template <template <class> class L, template <class> class S, class N>
const TlkString &Attribute<TlkString, L, S, N>::Get() const
{
    return this->value;
}

template <template <class> class L, template <class> class S, class N>
TlkString &Attribute<TlkString, L, S, N>::GetRef()
{
    return this->value;
}

template <template <class> class L, template <class> class S, class N>
TlkString *Attribute<TlkString, L, S, N>::GetValueAddress()
{
    return &static_cast<S<TlkString> *>(this)->value;
}

// One shared out-of-line body in the exe (0x00403C70), defined in src/Data/Attribute.cpp; callers do not see it.
template <> TlkString *Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>::GetValueAddress();

template <template <class> class L, template <class> class S, class N>
void *Attribute<TlkString, L, S, N>::FindMember(unsigned int id)
{
    return L<TlkString>::FindMemberPolicy(this->StoragePtr(), id);
}

template <template <class> class L, template <class> class S, class N> Attribute<TlkString, L, S, N>::~Attribute()
{
}

template <template <class> class L, template <class> class S, class N>
bool Attribute<TlkString, L, S, N>::HasMember(unsigned int id)
{
    return L<TlkString>::HasMemberPolicy(this->StoragePtr(), id);
}

template <template <class> class L, template <class> class S, class N>
void Attribute<TlkString, L, S, N>::AddMember(unsigned int id, SmartData::IAttribute *member)
{
    L<TlkString>::AddMemberPolicy(this->StoragePtr(), id, member);
    NotifyObservers();
}

template <template <class> class L, template <class> class S, class N>
void Attribute<TlkString, L, S, N>::RemoveMember(unsigned int id)
{
    L<TlkString>::RemoveMemberPolicy(this->StoragePtr(), id);
    NotifyObservers();
}

template <template <class> class L, template <class> class S, class N>
void Attribute<TlkString, L, S, N>::SetMemberName(const ECBase::ECString *name, unsigned int id)
{
    L<TlkString>::SetMemberNamePolicy(this->StoragePtr(), name, id);
}

template <template <class> class L, template <class> class S, class N>
unsigned int Attribute<TlkString, L, S, N>::GetMemberId(const ECBase::ECString *name)
{
    return L<TlkString>::GetMemberIdPolicy(this->StoragePtr(), name);
}

template <template <class> class L, template <class> class S, class N>
ECBase::ECString *Attribute<TlkString, L, S, N>::GetMemberName(unsigned int id)
{
    return this->GetMemberNamePolicy(this->StoragePtr(), id);
}

template <template <class> class L, template <class> class S, class N> bool Attribute<TlkString, L, S, N>::vf20()
{
    return false;
}

template <template <class> class L, template <class> class S, class N>
void Attribute<TlkString, L, S, N>::NotifyObservers()
{
    ObserverNotification::TailCallNotifyObservers(this);
}

template <template <class> class L, template <class> class S, class N>
void Attribute<TlkString, L, S, N>::SetFromText(const ECBase::ECString *text)
{
    LocString local(*GetValueAddress());
    local.SetText(*text);
    Set(local);
}

template <template <class> class L, template <class> class S, class N>
ECBase::ECString *Attribute<TlkString, L, S, N>::GetTextInto(ECBase::ECString *out)
{
    *out = *GetValueAddress()->GetText();
    return out;
}

template <template <class> class L, template <class> class S, class N>
ECBase::ECString Attribute<TlkString, L, S, N>::GetText()
{
    ECBase::ECString result;
    result = *GetValueAddress()->GetText();
    return result;
}

template <template <class> class L, template <class> class S, class N> double Attribute<TlkString, L, S, N>::GetNumber()
{
    return 0.0;
}

template <template <class> class L, template <class> class S, class N>
const int *Attribute<TlkString, L, S, N>::GetTypeTag()
{
    return Detail::AttributeTag<Attribute>::Get(this);
}

template <template <class> class L, template <class> class S, class N>
bool Attribute<TlkString, L, S, N>::SetFromAttribute(SmartData::IAttribute *other)
{
    if (GetTypeTag() == other->GetTypeTag())
    {
        Set(static_cast<Attribute *>(other)->Get());
        return true;
    }
    return false;
}

template <template <class> class L, template <class> class S, class N>
int Attribute<TlkString, L, S, N>::GetMemberCount()
{
    return L<TlkString>::GetMemberCountPolicy(this->StoragePtr());
}

template <template <class> class L, template <class> class S, class N>
void *Attribute<TlkString, L, S, N>::CreateMemberIterator()
{
    return L<TlkString>::CreateMemberIteratorPolicy(this->StoragePtr());
}

template <template <class> class L, template <class> class S, class N>
Messages::Observable *Attribute<TlkString, L, S, N>::GetObservable()
{
    return N::GetObservable();
}

template <template <class> class L, template <class> class S, class N> void *Attribute<TlkString, L, S, N>::GetOwner()
{
    return L<TlkString>::GetOwnerPolicy(this->StoragePtr());
}

template <template <class> class L, template <class> class S, class N> void Attribute<TlkString, L, S, N>::RefreshData()
{
}

template <template <class> class L, template <class> class S, class N>
Attribute<TlkString, L, S, N> *Attribute<TlkString, L, S, N>::Set(typename AttributeArg<TlkString>::Type newValue)
{
    if (this->value != newValue)
    {
        static_cast<LocString &>(this->value) = newValue;
        ObserverNotification::TailCallNotifyObservers(this);
    }
    return this;
}
} // namespace SmartData
