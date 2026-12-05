#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "TlkString.h"

#include "AbilityInstance.h"

// The executable calls construction, copy assignment and vector cleanup out of
// line for these resets.
typedef ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >
    AbilityInstanceArray;
template <> __forceinline AbilityInstanceArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<bool> > BoolAttributeArray;
template <> __forceinline BoolAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<short> > ShortAttributeArray;
template <>
inline __declspec(noinline) short SmartData::Attribute<short, SmartData::NoMemberLookup>::Get() const throw()
{
    return this->value;
}
template <> __forceinline ShortAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<TlkString> > TlkAttributeArray;
template <> __forceinline TlkAttributeArray::~ECDynArray()
{
}

namespace ECBase
{
// Defined out of line in src/Core/ECDynArray.cpp (0x006F12C0).
template <> void ECDynArray<SmartData::Attribute<TlkString> >::Resize(unsigned int count);

template <> __forceinline void ECDynArrayResizeDefault(std::vector<SmartData::Attribute<TlkString> > &v, unsigned int n)
{
    static_cast<ECDynArray<SmartData::Attribute<TlkString> > &>(v).Resize(n);
}
} // namespace ECBase

namespace SmartData
{
// Defined out of line in src/Data/Attribute.cpp (0x006EB390, 152 bytes).
template <> Attribute<TlkString>::Attribute(const Attribute &);
// Defined out of line in src/Data/Attribute.cpp (0x006ED4B0, 100 bytes).
template <> Attribute<TlkString> &Attribute<TlkString>::operator=(const Attribute &);
} // namespace SmartData

template __declspec(noinline) SmartData::Attribute<TlkString> *stdext::unchecked_copy<
    SmartData::Attribute<TlkString> *, SmartData::Attribute<TlkString> *>(SmartData::Attribute<TlkString> *,
                                                                          SmartData::Attribute<TlkString> *,
                                                                          SmartData::Attribute<TlkString> *);

typedef ECBase::ECDynArray<SmartData::Attribute<unsigned int> > UnsignedAttributeArray;
template <> __forceinline UnsignedAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<float> > FloatAttributeArray;
template <> __forceinline FloatAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<unsigned int> UIntArray;
template __declspec(noinline) std::vector<unsigned int>::~vector();
template <> __forceinline UIntArray::~ECDynArray()
{
}

// FUNCTION: 0x0062E250 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup>>>
template void SmartData::ArrayFromText<AbilityInstanceArray>(void *, AbilityInstanceArray *);

// FUNCTION: 0x006362E0 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<bool>>>
template void SmartData::ArrayFromText<BoolAttributeArray>(void *, BoolAttributeArray *);

// FUNCTION: 0x006B9C40 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<short>>>
template void SmartData::ArrayFromText<ShortAttributeArray>(void *, ShortAttributeArray *);

// FUNCTION: 0x006F1B90 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<TlkString>>>
template void SmartData::ArrayFromText<TlkAttributeArray>(void *, TlkAttributeArray *);

// FUNCTION: 0x0076B830 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<unsigned int>>>
template void SmartData::ArrayFromText<UnsignedAttributeArray>(void *, UnsignedAttributeArray *);

// FUNCTION: 0x007B7960 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<float>>>
template void SmartData::ArrayFromText<FloatAttributeArray>(void *, FloatAttributeArray *);

// FUNCTION: 0x00634DB0
template <> inline __declspec(noinline) void SmartData::ArrayFromText<UIntArray>(void *, UIntArray *destination)
{
    *destination = UIntArray(0);
}

void EmitCoreECDynArrayReset(void *p)
{
    SmartData::ArrayFromText<UIntArray>(0, static_cast<UIntArray *>(p));
}
