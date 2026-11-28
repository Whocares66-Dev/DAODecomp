#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "TlkString.h"

class AbilityInstance;

// The executable calls construction, copy assignment and vector cleanup out of
// line for these resets.
typedef ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >
    AbilityInstanceArray;
template <> AbilityInstanceArray::ECDynArray(unsigned int);
template <> AbilityInstanceArray &AbilityInstanceArray::operator=(const AbilityInstanceArray &);
template <> void std::vector<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >::_Tidy();
template <> __forceinline AbilityInstanceArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<bool> > BoolAttributeArray;
template <> BoolAttributeArray::ECDynArray(unsigned int);
template <> BoolAttributeArray &BoolAttributeArray::operator=(const BoolAttributeArray &);
template <> void std::vector<SmartData::Attribute<bool> >::_Tidy();
template <> __forceinline BoolAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<short> > ShortAttributeArray;
template <> ShortAttributeArray::ECDynArray(unsigned int);
template <> ShortAttributeArray &ShortAttributeArray::operator=(const ShortAttributeArray &);
template <> void std::vector<SmartData::Attribute<short> >::_Tidy();
template <> __forceinline ShortAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<TlkString> > TlkAttributeArray;
template <> TlkAttributeArray::ECDynArray(unsigned int);
template <> TlkAttributeArray &TlkAttributeArray::operator=(const TlkAttributeArray &);
template <> void std::vector<SmartData::Attribute<TlkString> >::_Tidy();
template <> __forceinline TlkAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<unsigned int> > UnsignedAttributeArray;
template <> UnsignedAttributeArray::ECDynArray(unsigned int);
template <> UnsignedAttributeArray &UnsignedAttributeArray::operator=(const UnsignedAttributeArray &);
template <> void std::vector<SmartData::Attribute<unsigned int> >::_Tidy();
template <> __forceinline UnsignedAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<SmartData::Attribute<float> > FloatAttributeArray;
template <> FloatAttributeArray::ECDynArray(unsigned int);
template <> FloatAttributeArray &FloatAttributeArray::operator=(const FloatAttributeArray &);
template <> void std::vector<SmartData::Attribute<float> >::_Tidy();
template <> __forceinline FloatAttributeArray::~ECDynArray()
{
}

typedef ECBase::ECDynArray<unsigned int> UIntArray;
template <> UIntArray::ECDynArray(unsigned int);
template <> UIntArray &UIntArray::operator=(const UIntArray &);
template <> void std::vector<unsigned int>::_Tidy() throw();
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
