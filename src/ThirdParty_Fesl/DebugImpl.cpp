// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include <stdio.h>
#include "Fesl/DebugImpl.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/MemberCallback.h"
#include "TransactorImpl.h"
#include <string.h>
#include "Fesl/PendingTransaction.h"
#include "Fesl/SystemService.h"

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
    if (flushCallback)
        reinterpret_cast<void(__cdecl *)(const char *, const char *, int)>(flushCallback)(expr, file, line);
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
