#include "PCH/DataPCH.h"
#include <sstream>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/AttributeFormatters.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include "AbilityInstance.h"

class PRCInstalledContent;
class PRCDownloadingContent;
class PRCOffer;

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > AttributeMembers;

namespace SmartData
{
template <class T> void __cdecl StringToValue(const ECBase::ECString &text, T *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

template <class T> void ValueToString(T *value, ECBase::ECString *outString)
{
    std::wstringstream ss;
    ss << *value;
    outString->Assign(ss.str().c_str());
}

} // namespace SmartData

// FUNCTION: 0x004A06C0 SmartData::StringToValue<short>
template void __cdecl SmartData::StringToValue<short>(const ECBase::ECString &text, short *value);

// FUNCTION: 0x004A0770 SmartData::ValueToString<short>
template void SmartData::ValueToString<short>(short *value, ECBase::ECString *outString);

template <>
__declspec(noinline) inline AbilityInstance *SmartData::Attribute<AbilityInstance *,
                                                                  SmartData::PointerMemberLookup>::Get() const throw()
{
    return value;
}

// FUNCTION: 0x004A1CA0
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<AbilityInstance *,
                                                                  SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    IntegerToECString(reinterpret_cast<int>(Get()), &result);
    return result;
}

template <>
__declspec(noinline) inline SmartData::SmartObject *SmartData::Attribute<SmartData::SmartObject *,
                                                                         SmartData::PointerMemberLookup>::Get() const
    throw()
{
    return value;
}

// Folded with 0x004A1CA0 in DAOrigins.exe (125B).
template <> ECBase::ECString SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    IntegerToECString((int)Get(), &result);
    return result;
}

template <>
__declspec(noinline) inline short SmartData::Attribute<short, SmartData::NoMemberLookup>::Get() const throw()
{
    return value;
}

// FUNCTION: 0x004A1D90
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<short, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString result;
    short value = Get();
    SmartData::ValueToString<short>(&value, &result);
    return result;
}

// FUNCTION: 0x004AB920
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCInstalledContent *> >::GetMemberName(
    ECBase::ECDynArray<PRCInstalledContent *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x004AB9F0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent *> >::GetValue()
{
    PRCInstalledContent *obj = *(PRCInstalledContent **)view->GetOrDefault(index);
    if (obj != 0)
        return (char *)obj + 0x1c;
    return 0;
}

// FUNCTION: 0x004ABAB0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCDownloadingContent *> >::GetMemberName(
    ECBase::ECDynArray<PRCDownloadingContent *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x004ABB80
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCDownloadingContent *> >::GetValue()
{
    PRCDownloadingContent **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x004ABC40
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer *> >::GetMemberName(
    ECBase::ECDynArray<PRCOffer *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x004ABD10
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCOffer *> >::GetValue()
{
    PRCOffer **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x00895130
SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<AttributeMembers>(other.value)
{
}

void EmitFreeFunctionAttrGetTexts(void *p)
{
    static_cast<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> *>(p)
        ->SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetText();
    static_cast<SmartData::Attribute<short, SmartData::NoMemberLookup> *>(p)
        ->SmartData::Attribute<short, SmartData::NoMemberLookup>::GetText();
}
