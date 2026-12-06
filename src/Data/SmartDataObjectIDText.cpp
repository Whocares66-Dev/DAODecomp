#include "PCH/DataPCH.h"
#include "SmartData/Attribute.h"
#include "SmartData/AttributeFormatters.h"

template <>
__declspec(noinline) inline unsigned int SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::Get() const
    throw()
{
    return value;
}

// FUNCTION: 0x00613AB0
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::GetText()
{
    ECBase::ECString result;
    unsigned int value = Get();
    FormatUIntToWString(&value, &result);
    return result;
}

void EmitSmartDataObjectIDTextSpecializations(void *p)
{
    typedef SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup> EmitAttrT_ExplicitGetText;
    static_cast<EmitAttrT_ExplicitGetText *>(p)->EmitAttrT_ExplicitGetText::GetText();
}
