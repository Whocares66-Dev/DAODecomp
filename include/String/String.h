#pragma once
#include "ECBase/ECString.h"
#include <sstream>

namespace String
{
void __cdecl TextToInt(const ECBase::ECString &text, int *value); // 0x00413170
void __cdecl IntToText(int *value, ECBase::ECString *out);        // 0x00413220
void __cdecl ToFloat(const ECBase::ECString &text, float *value); // 0x00458470
inline __declspec(noinline) void __cdecl FromFloat(float *value, ECBase::ECString *textOut)
{
    std::wstringstream ss;
    ss << *value;
    textOut->Assign(ss.str().c_str());
}
void __cdecl StripPathAndExtension(ECBase::ECString *text); // 0x0052BEC0
int __cdecl EqualsNoCase(const ECBase::PoolString *a,
                         const ECBase::PoolString *b); // 0x00851E00
} // namespace String
