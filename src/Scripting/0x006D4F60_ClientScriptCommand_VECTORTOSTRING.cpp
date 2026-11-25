#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw

class ClientScriptCommand {
public:
    int VECTORTOSTRING(int commandId, int argumentCount);
};

__declspec(align(16)) struct Vec4f {
    float v[3];
};

#pragma inline_depth(0)
// FUNCTION: 0x006D4F60
int ClientScriptCommand::VECTORTOSTRING(int commandId, int argumentCount)
{
    Vec4f vec;
    vec.v[0] = 0.0;
    vec.v[1] = 0.0;
    vec.v[2] = 0.0;
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopVector(vec.v) == 0)
        return -0x27f;
    ECBase::ECString::Format(&s, L"%f, %f, %f", vec.v[0], vec.v[1], vec.v[2]);
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return -0x27e;
    return 0;
}
