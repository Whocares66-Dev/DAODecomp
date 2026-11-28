#include "SmartData/NullAttribute.h"

namespace ECBase
{
namespace ECString
{
void __cdecl Format(void *dest, unsigned short *format, ...);
}
} // namespace ECBase

// From src/Data/0x005C5EB0_SmartData_NullAttribute_GetText.cpp
// FUNCTION: 0x005C5EB0
std::wstring SmartData::NullAttribute::GetText()
{
    std::wstring r;
    void *p;
    if (this->name.capacity >= 8)
        p = (void *)*(int *)this->name.buffer;
    else
        p = &*(int *)this->name.buffer;
    ECBase::ECString::Format(&r, (unsigned short *)L"NULL (%ls)", p);
    return r;
}

// From src/Data/0x005C5F40_SmartData_NullAttribute_GetTextInto.cpp
// FUNCTION: 0x005C5F40
void *SmartData::NullAttribute::GetTextInto(void *outText)
{
    void *p;
    if (this->name.capacity >= 8)
        p = (void *)*(int *)this->name.buffer;
    else
        p = &*(int *)this->name.buffer;
    ECBase::ECString::Format(outText, (unsigned short *)L"NULL (%ls)", p);
    return outText;
}

// From src/Data/0x005C5E20_SmartData_NullAttribute_NullAttribute.cpp
// FUNCTION: 0x005C5E20
SmartData::NullAttribute::~NullAttribute()
{
}
