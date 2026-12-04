#include <sstream>
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"

namespace Convert
{
void StringToUint16(const ECBase::ECString &text, unsigned short *value);
}

namespace Convert
{
void Uint16ToString(unsigned short *value, ECBase::ECString *outString);
}

// From src/Core/0x006F4D90_Convert_StringToUint16.cpp
// FUNCTION: 0x006F4D90
void Convert::StringToUint16(const ECBase::ECString &text, unsigned short *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// From src/Core/0x006F4E40_Convert_Uint16ToString.cpp
// FUNCTION: 0x006F4E40
void Convert::Uint16ToString(unsigned short *value, ECBase::ECString *outString)
{
    std::wstringstream ss;
    ss << *value;
    outString->Assign(ss.str().c_str());
}

template <> inline __declspec(noinline) unsigned short SmartData::Attribute<unsigned short>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x006F5C90
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString text;
    unsigned short value = Get();
    Convert::Uint16ToString(&value, &text);
    return text;
}

void EmitAttributeUint16GetText(SmartData::Attribute<unsigned short, SmartData::NoMemberLookup> *a)
{
    a->SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::GetText();
}
