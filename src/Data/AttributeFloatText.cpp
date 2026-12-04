// String::FromFloat and Attribute<float>'s text, one unit:
// (0x00458520, 0x005E6110): GetText's register allocation needs FromFloat's
// body in the same unit, while String::FromFloat needs std::wstring::~wstring
// inlined (not declared out of line as in Attribute.cpp's include closure).
#include <sstream>
#include "SmartData/Attribute.h"
#include "String/String.h"

namespace String
{
// FUNCTION: 0x00458520
void __cdecl FromFloat(float *value, ECBase::ECString *textOut)
{
    std::wstringstream ss;
    ss << *value;
    textOut->Assign(ss.str().c_str());
}
} // namespace String

template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return this->value;
}

// FUNCTION: 0x005E6110
template <> inline __declspec(noinline) ECBase::ECString SmartData::Attribute<float, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString text;
    float value = Get();
    String::FromFloat(&value, &text);
    return text;
}

void EmitAttributeFloatGetText(SmartData::Attribute<float, SmartData::NoMemberLookup> *a)
{
    a->SmartData::Attribute<float, SmartData::NoMemberLookup>::GetText();
}
