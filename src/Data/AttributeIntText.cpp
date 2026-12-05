// String::IntToText and Attribute<int>'s text, one unit as the exe has them
// (0x00413220, 0x00413430): GetText's register allocation needs IntToText's
// body in the same unit, compiled with the stream's members inline (String.h
// declares them out of line for String.cpp).
#include "PCH/DataPCH.h"
#include <sstream>
#include "SmartData/Attribute.h"

namespace String
{
// FUNCTION: 0x00413170
void __cdecl TextToInt(const ECBase::ECString &text, int *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// FUNCTION: 0x00413220
void __cdecl IntToText(int *value, ECBase::ECString *out)
{
    std::wstringstream stream(std::ios_base::in | std::ios_base::out);
    stream.operator<<(static_cast<long>(*value));
    out->Assign(stream.str().c_str());
}
} // namespace String

template <> inline __declspec(noinline) int SmartData::Attribute<int>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x00413430
template <> inline __declspec(noinline) ECBase::ECString SmartData::Attribute<int, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString text;
    int value = Get();
    String::IntToText(&value, &text);
    return text;
}

void EmitAttributeIntGetText(SmartData::Attribute<int, SmartData::NoMemberLookup> *a)
{
    a->SmartData::Attribute<int, SmartData::NoMemberLookup>::GetText();
}
