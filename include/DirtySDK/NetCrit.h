#pragma once

#include <windows.h>

namespace DirtySDK
{

struct NetCrit
{
    DWORD threadId;
    unsigned int recursion;
    LONG locked;
    CRITICAL_SECTION section;
};

} // namespace DirtySDK
