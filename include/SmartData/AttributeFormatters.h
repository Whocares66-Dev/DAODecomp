#pragma once
#include <sstream>
#include "ECBase/ECString.h"

namespace String
{
inline void __cdecl FromFloat(float *value, ECBase::ECString *textOut)
{
    std::wstringstream ss;
    ss << *value;
    textOut->Assign(ss.str().c_str());
}
} // namespace String
