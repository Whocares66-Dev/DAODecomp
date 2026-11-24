#include "../../include/GFxLog.h"

int __cdecl __vsnprintf_s(char*, size_t, size_t, const char*, va_list);

// From src/ThirdParty_Scaleform/0x0090CED0_FUN_0090CED0.cpp
// FUNCTION: 0x0090CED0
void GFxLog::LogMessageVarg(LogMessageType, const char* format, va_list args)
{
    char buffer[2048];
    buffer[0] = 0;
    if (__vsnprintf_s(buffer, sizeof(buffer), -1, format, args) == -1)
        buffer[2047] = 0;
    OutputDebugStringA(buffer);
}

GFxLog::~GFxLog() throw() {}
