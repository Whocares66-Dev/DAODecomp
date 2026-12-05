// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/NetCrit.h"
#include <new>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <windows.h>
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/MemberCallback.h"
#include "TransactorImpl.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/SystemService.h"

extern "C" void __cdecl __debugbreak();
#pragma intrinsic(__debugbreak)

extern unsigned char DAT_00BF1DE8;
Fesl::Debug *DAT_00C1D9E8 = 0;
void __cdecl FUN_0041DF70(int context, const char *text);
static void __cdecl NoOp()
{
}

// FUNCTION: 0x0041CAD0 Fesl::Debug::`scalar deleting destructor'

// FUNCTION: 0x0041CD70
void Fesl::DebugImpl::SetFlushCallback(void (*callback)())
{
    flushCallback = callback;
}

// FUNCTION: 0x0041DD90
void Fesl::DebugImpl::SetOutputCallback(int context, void(__cdecl *callback)(int, const char *))
{
    outputCallback = callback;
    unk0C = context;
}

// FUNCTION: 0x0041DDB0
void Fesl::DebugImpl::Write(const char *text)
{
    Printf(strlen(text), "%s", text);
}

// FUNCTION: 0x0041DDF0
void Fesl::DebugImpl::FUN_0041DDF0(unsigned size)
{
    vf28();
    bufferSize = (size & ~7) + 128;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    buffer = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(bufferSize, 0));
    memset(buffer, 0, bufferSize);
}

// FUNCTION: 0x0041DE50
bool Fesl::DebugImpl::vf28()
{
    if (buffer)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(buffer, 0);
        buffer = 0;
        bufferSize = 0;
        return true;
    }
    return false;
}

// FUNCTION: 0x0041DEA0
void __cdecl Fesl::DebugImpl::Printf(unsigned size, const char *format, ...)
{
    if (outputCallback)
    {
        DirtySDK::NetCritEnter(reinterpret_cast<DirtySDK::NetCrit *>(crit));
        if (size > bufferSize || !buffer)
            FUN_0041DDF0(size);
        va_list args;
        va_start(args, format);
        vsprintf(buffer, format, args);
        outputCallback(unk0C, buffer);
        DirtySDK::NetCritLeave(reinterpret_cast<DirtySDK::NetCrit *>(crit));
    }
}

// FUNCTION: 0x0041DF00
int Fesl::DebugImpl::vf20(int error, const char *source, const char *file, long line)
{
    char storage[384];
    if (error && outputCallback)
    {
        sprintf(storage, "error %d from '%.128s' at %.128s:%ld\n", error, source, file, line);
        Write(storage);
    }
    return 0;
}

// FUNCTION: 0x0041DF60
Fesl::Debug *Fesl::Debug::GetInstance()
{
    return DAT_00C1D9E8;
}

// FUNCTION: 0x0041DF70
void __cdecl FUN_0041DF70(int, const char *message)
{
    if (DAT_00BF1DE8 == 1 && *message != '\n')
    {
        __time64_t now;
        _time64(&now);
        char *t = asctime(_localtime64(&now)) + 11;
        t[strlen(t) - 5] = 0;
        printf("%s: %s", t, message);
    }
    else
    {
        printf("%s", message);
    }
    int n = strlen(message) - 1;
    if (n > 0 && message[n] == '\n')
        DAT_00BF1DE8 = 1;
    else
        DAT_00BF1DE8 = 0;
}

// Outputs the diagnostic and breaks into the debugger.
// FUNCTION: 0x00421060
void FUN_00421060(const char *message)
{
    OutputDebugStringA(message);
    __debugbreak();
    __assume(0);
}

// FUNCTION: 0x00422BF0
Fesl::DebugImpl::DebugImpl()
{
    outputCallback = FUN_0041DF70;
    flushCallback = NoOp;
    unk0C = 0;
    bufferSize = 0x400;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    buffer = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(bufferSize, 0));
    memset(buffer, 0, bufferSize);
    DirtySDK::NetCritInit(reinterpret_cast<DirtySDK::NetCrit *>(crit), "PlasmaLoggingCrit");
    enabled = true;
}

// FUNCTION: 0x00422C70
void Fesl::DebugImpl::Enable()
{
    enabled = true;
}

// FUNCTION: 0x00422C80
void Fesl::DebugImpl::Disable()
{
    enabled = false;
}

// FUNCTION: 0x00422C90
Fesl::DebugImpl::~DebugImpl() throw()
{
    if (buffer)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(buffer, 0);
        buffer = 0;
        bufferSize = 0;
    }
    DirtySDK::NetCritKill(reinterpret_cast<DirtySDK::NetCrit *>(crit));
}

__forceinline void Fesl::DebugImpl::operator delete(void *p)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        DAT_00C1D9E0->vf08_Free(p, 0);
    else
        free(p);
}

// FUNCTION: 0x00427580
void Fesl::Debug::Init()
{
    if (!DAT_00C1D9E8)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
        {
            DebugImpl *p = (DebugImpl *)DAT_00C1D9E0->vf07_Allocate(0x40, 0);
            if (p)
                DAT_00C1D9E8 = new (p) DebugImpl;
            else
                DAT_00C1D9E8 = 0;
        }
        else
        {
            OutputDebugStringA("Cannot call Fesl::Debug::Init without first calling "
                               "Fesl::Allocator::Init\n");
        }
    }
}

// FUNCTION: 0x004275E0 Fesl::DebugImpl::`scalar deleting destructor'

// Formats and reports an assertion, then invokes the optional callback.
// FUNCTION: 0x00427630
int Fesl::DebugImpl::vf18(const char *expr, const char *file, int line)
{
    char buffer[384];
    sprintf(buffer, "assert '%.128s' at %.128s:%ld failed\n", expr, file, (long)line);
    Write(buffer);
    if (NullLogger::GetInstance()->vf04(6, 0, 0))
    {
        NullLogger::GetInstance()->vf18(line, "", file, expr, expr);
    }
    if (assertCallback)
        assertCallback(expr, file, line);
    return 0;
}

// Formats a "verify ... failed" message and logs it.
// FUNCTION: 0x00427710
int Fesl::DebugImpl::vf1C(const char *expr, const char *file, int line)
{
    char buf[384];
    sprintf(buf, "verify '%.128s' at %.128s:%ld failed\n", expr, file, (long)line);
    if (NullLogger::GetInstance()->vf04(6, 0, 0))
    {
        NullLogger::GetInstance()->vf18(line, "", file, expr, expr);
    }
    Write(buf);
    return 0;
}

// FUNCTION: 0x0042C2D0
void FUN_0042C2D0()
{
    Fesl::Debug::Init();
}

bool Fesl::DebugImpl::HasOutputCallback() const
{
    return outputCallback ? true : false;
}

unsigned char DAT_00BF1DE8 = 1;
