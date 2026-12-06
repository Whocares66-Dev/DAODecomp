#include "PCH/DataPCH.h"
#include <sstream>
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "SmartData/AttributeFormatters.h"
#include "AbilityInstance.h"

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

void EmitFreeFunctionAttrGetTexts(void *p)
{
    static_cast<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> *>(p)
        ->SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetText();
    static_cast<SmartData::Attribute<short, SmartData::NoMemberLookup> *>(p)
        ->SmartData::Attribute<short, SmartData::NoMemberLookup>::GetText();
}
