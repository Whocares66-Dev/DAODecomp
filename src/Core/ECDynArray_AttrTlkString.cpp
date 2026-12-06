#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "TlkString.h"

using SmartData::Attribute;

template <>
std::vector<Attribute<TlkString> > &std::vector<Attribute<TlkString> >::operator=(
    const std::vector<Attribute<TlkString> > &other);

// FUNCTION: 0x006F0F30 std::operator==<SmartData::Attribute<TlkString>>
// FUNCTION: 0x006F0FE0 ECBase::ECDynArray<Attribute<TlkString> >::operator==
template bool ECBase::ECDynArray<Attribute<TlkString> >::operator==(const ECBase::ECDynArray<Attribute<TlkString> > &);

// FUNCTION: 0x006F1000 ECBase::ECDynArray<Attribute<TlkString> >::operator!=
template bool ECBase::ECDynArray<Attribute<TlkString> >::operator!=(const ECBase::ECDynArray<Attribute<TlkString> > &);

// FUNCTION: 0x006F11F0 ECBase::ECDynArray<Attribute<TlkString> >::ECDynArray
template ECBase::ECDynArray<Attribute<TlkString> >::ECDynArray(const ECBase::ECDynArray<Attribute<TlkString> > &);

// FUNCTION: 0x006F1250 ECBase::ECDynArray<Attribute<TlkString> >::operator=
template ECBase::ECDynArray<Attribute<TlkString> > &ECBase::ECDynArray<Attribute<TlkString> >::operator=(
    const ECBase::ECDynArray<Attribute<TlkString> > &);

namespace SmartData
{
// Defined out of line in src/Data/Attribute.cpp (0x006EB390, 152 bytes).
template <> Attribute<TlkString>::Attribute(const Attribute &);
// Memberwise assignment (0x006ED4B0); visible inline here so _Copy_opt (0x006ED520)
// inlines it and unchecked_copy (0x006EF3C0) / vector::erase (0x006EFF60) match the exe.
template <> inline Attribute<TlkString> &Attribute<TlkString>::operator=(const Attribute &other)
{
    const TlkString *value = &other ? &other.value : 0;
    value->CopyTo(&this->value);
    const ObserverNotification *notification = &other ? &other : 0;
    observers = notification->observers;
    return *this;
}
} // namespace SmartData

// FUNCTION: 0x006F12C0
template <> inline __declspec(noinline) void ECBase::ECDynArray<Attribute<TlkString> >::Resize(unsigned int count)
{
    resize(count, LocString());
}
extern __declspec(selectany) void (ECBase::ECDynArray<Attribute<TlkString> >::*const g_emit_AttrTlkString_Resize)(
    unsigned int) = &ECBase::ECDynArray<Attribute<TlkString> >::Resize;

// FUNCTION: 0x006ED4B0 SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::operator=
