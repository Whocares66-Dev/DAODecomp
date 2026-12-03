#include "SmartData/NullAttribute.h"

// From src/Data/0x005C5EB0_SmartData_NullAttribute_GetText.cpp
// FUNCTION: 0x005C5EB0
ECBase::ECString SmartData::NullAttribute::GetText()
{
    ECBase::ECString r;
    ECBase::ECString::Format(&r, L"NULL (%ls)", name.c_str());
    return r;
}

// From src/Data/0x005C5F40_SmartData_NullAttribute_GetTextInto.cpp
// FUNCTION: 0x005C5F40
void *SmartData::NullAttribute::GetTextInto(void *outText)
{
    ECBase::ECString::Format(outText, L"NULL (%ls)", name.c_str());
    return outText;
}

// From src/Data/0x005C5E20_SmartData_NullAttribute_NullAttribute.cpp
// FUNCTION: 0x005C5E20
SmartData::NullAttribute::~NullAttribute()
{
}

SmartData::NullAttribute SmartData::g_nullAttribute;

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool SmartData::NullAttribute::vf20()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SmartData::NullAttribute::AddMember(unsigned int,void *)
{}

// the exe folds this trivial body with Stub::ReturnZeroFloat (0x0083A430)
double SmartData::NullAttribute::GetNumber()
{
    return 0.0f;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool SmartData::NullAttribute::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool SmartData::NullAttribute::SetFromAttribute(void *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero_4 (0x009BD510)
unsigned int SmartData::NullAttribute::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int * SmartData::NullAttribute::GetTypeTag()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SmartData::NullAttribute::RemoveMember(unsigned int)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SmartData::NullAttribute::SetFromText(void *)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SmartData::NullAttribute::NotifyObservers()
{}

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
unsigned char SmartData::NullAttribute::SetMemberName(void *,unsigned int)
{}
#pragma warning(pop)
