#include "ECBase/ECString.h"

extern unsigned char g_physicsReportErrors;

namespace Physics {
class ErrorStream {
public:
    static int __stdcall reportAssertViolation(char* param_1, char* param_2, int line);
};
}

// FUNCTION: 0x00818AE0
int __stdcall Physics::ErrorStream::reportAssertViolation(char* param_1, char* param_2, int line)
{
    if (g_physicsReportErrors != 0) {
        ECBase::ECString msg(L"access violation : ");
        msg.append(param_1);
        msg.append(L"(");
        msg.append(param_2);
        msg.append(L" line ");
        msg.append((long)line);
        msg.append(L")");
    }
    return 0;
}
