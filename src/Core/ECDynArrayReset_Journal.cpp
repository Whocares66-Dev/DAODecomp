#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "TlkString.h"

typedef ECBase::ECDynArray<SmartData::Attribute<TlkString> > TlkAttributeArray;
template <> __forceinline TlkAttributeArray::~ECDynArray()
{
}

namespace ECBase
{
// Defined out of line in src/Core/ECDynArray_AttrTlkString.cpp (0x006F12C0).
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

// FUNCTION: 0x006F1B90 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<TlkString>>>
template void SmartData::ArrayFromText<TlkAttributeArray>(void *, TlkAttributeArray *);
