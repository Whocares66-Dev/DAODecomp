#include "Physics/ErrorStream.h"
#include "ECBase/ECString.h"

bool g_physicsReportErrors = true;

// FUNCTION: 0x00818870
void Physics::ErrorStream::reportError(NxErrorCode code, const char *message, const char *file, int line)
{
    if (g_physicsReportErrors != 0)
    {
        ECBase::ECString msg(L"");
        msg.append(file);
        msg.append(L" (");
        msg.append(static_cast<long>(line));
        msg.append(L") :");
        switch (code)
        {
        case NXE_INVALID_PARAMETER:
            msg.append(L"Invalid Parameter");
            break;
        case NXE_INVALID_OPERATION:
            msg.append(L"Invalid Operation");
            break;
        case NXE_OUT_OF_MEMORY:
            msg.append(L"Out of Memory");
            break;
        case NXE_INTERNAL_ERROR:
            msg.append(L"Internal Error");
            break;
        default:
            msg.append(L"Unknown Error");
            break;
        case NXE_ASSERTION:
            msg.append(L"Assertion");
            break;
        case NXE_DB_INFO:
            msg.append(L"DB Info");
            break;
        case NXE_DB_WARNING:
            msg.append(L"DB Warning");
            break;
        case NXE_DB_PRINT:
            msg.append(L"DB Print");
            break;
        }
        msg.append(L": ");
        msg.append(message);
    }
}

// FUNCTION: 0x00818AE0
NxAssertResponse Physics::ErrorStream::reportAssertViolation(const char *message, const char *file, int line)
{
    if (g_physicsReportErrors != 0)
    {
        ECBase::ECString msg(L"access violation : ");
        msg.append(message);
        msg.append(L"(");
        msg.append(file);
        msg.append(L" line ");
        msg.append(static_cast<long>(line));
        msg.append(L")");
    }
    return NX_AR_CONTINUE;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Physics::ErrorStream::print(char const *)
{
}
