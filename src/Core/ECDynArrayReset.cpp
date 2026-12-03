#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "TlkString.h"

class AbilityInstance;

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
template <> __forceinline ShortAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<TlkString> > TlkAttributeArray;
template <> __forceinline TlkAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<unsigned int> > UnsignedAttributeArray;
template <> __forceinline UnsignedAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<float> > FloatAttributeArray;
template <> __forceinline FloatAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<unsigned int> UIntArray;
template __declspec(noinline) void std::vector<unsigned int>::_Tidy() throw();
template <> __forceinline UIntArray::~ECDynArray()
{
}

template <class T> void ECBase::ECDynArray<T>::Reset(int, void *destination)
{
    *static_cast<ECDynArray<T> *>(destination) = ECDynArray<T>(0);
}

// FUNCTION: 0x0062E250 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup>>::Reset
template void AbilityInstanceArray::Reset(int, void *);

// FUNCTION: 0x006362E0 ECBase::ECDynArray<SmartData::Attribute<bool>>::Reset
template void BoolAttributeArray::Reset(int, void *);

// FUNCTION: 0x006B9C40 ECBase::ECDynArray<SmartData::Attribute<short>>::Reset
template void ShortAttributeArray::Reset(int, void *);

// FUNCTION: 0x006F1B90 ECBase::ECDynArray<SmartData::Attribute<TlkString>>::Reset
template void TlkAttributeArray::Reset(int, void *);

// FUNCTION: 0x0076B830 ECBase::ECDynArray<SmartData::Attribute<unsigned int>>::Reset
template void UnsignedAttributeArray::Reset(int, void *);

// FUNCTION: 0x007B7960 ECBase::ECDynArray<SmartData::Attribute<float>>::Reset
template void FloatAttributeArray::Reset(int, void *);

// FUNCTION: 0x00634DB0
template <> void UIntArray::Reset(int, void *destination)
{
    *static_cast<UIntArray *>(destination) = UIntArray(0);
}
