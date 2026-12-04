#include "SmartData/Attribute.h"
#include "AbilityInstance.h"
#include "ECBase/ECString.h"
#include <sstream>

std::wistream &__cdecl FUN_004D29F0(std::wistream &stream, unsigned char &value);

// From src/Data/0x0062BA50_SmartData_Attribute_operator.cpp
typedef SmartData::Attribute<class AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AbilityAttr;

// FUNCTION: 0x0062BA50 SmartData::operator==<AbilityInstance *,SmartData::PointerMemberLookup>
template bool SmartData::operator==(const AbilityAttr &, const AbilityAttr &);

namespace SmartData
{

// FUNCTION: 0x0073AFA0
void ConvertBoolFromString(void *text, unsigned char *out)
{
    std::wstringstream stream;
    static_cast<const ECBase::ECString *>(text)->WriteTo(stream);
    FUN_004D29F0(stream, *out);
}

// FUNCTION: 0x0073B050
void __cdecl ConvertBoolToString(const unsigned char *value, ECBase::ECString *outString)
{
    std::wstringstream ss;
    ss << (long)*value;
    outString->Assign(ss.str().c_str());
}
} // namespace SmartData

template <>
__declspec(noinline) inline unsigned char SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::Get() const
    throw()
{
    return value;
}

// From src/Data/0x0073B270_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x0073B270
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString text;
    unsigned char value = Get();
    SmartData::ConvertBoolToString(&value, &text);
    return text;
}

void EmitAttributeUCharGetText(SmartData::Attribute<unsigned char, SmartData::NoMemberLookup> *a)
{
    a->SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetText();
}
