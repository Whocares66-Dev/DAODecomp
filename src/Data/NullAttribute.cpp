#include "PCH/DataPCH.h"
#include "SmartData/NullAttribute.h"

extern ECBase::ECString g_emptyString;

// From src/Data/0x005C5E20_SmartData_NullAttribute_NullAttribute.cpp
// FUNCTION: 0x005C5E20
SmartData::NullAttribute::~NullAttribute()
{
}

// FUNCTION: 0x005C5E90 SmartData::NullAttribute::`scalar deleting destructor'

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
ECBase::ECString *SmartData::NullAttribute::GetTextInto(ECBase::ECString *outText)
{
    ECBase::ECString::Format(outText, L"NULL (%ls)", name.c_str());
    return outText;
}

SmartData::NullAttribute SmartData::g_nullAttribute;

// FUNCTION: 0x00ACFFC0 SmartData::`dynamic initializer for 'g_nullAttribute''
// FUNCTION: 0x00AD62B0 SmartData::`dynamic atexit destructor for 'g_nullAttribute''

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool SmartData::NullAttribute::vf20()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SmartData::NullAttribute::AddMember(unsigned int, SmartData::IAttribute *)
{
}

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
bool SmartData::NullAttribute::SetFromAttribute(SmartData::IAttribute *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero_4 (0x009BD510)
unsigned int SmartData::NullAttribute::GetMemberId(const ECBase::ECString *)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
const int *SmartData::NullAttribute::GetTypeTag()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SmartData::NullAttribute::RemoveMember(unsigned int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SmartData::NullAttribute::SetFromText(const ECBase::ECString *)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SmartData::NullAttribute::NotifyObservers()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SmartData::NullAttribute::SetMemberName(const ECBase::ECString *, unsigned int)
{
}

// folded in the exe with SmartData::IAttribute::FindMember (0x004AA9F0)
void *SmartData::NullAttribute::FindMember(unsigned int)
{
    return &SmartData::g_nullAttribute;
}

// folded in the exe with SmartData::IAttribute::GetMemberName (0x00403500)
ECBase::ECString *SmartData::NullAttribute::GetMemberName(unsigned int)
{
    return &g_emptyString;
}
