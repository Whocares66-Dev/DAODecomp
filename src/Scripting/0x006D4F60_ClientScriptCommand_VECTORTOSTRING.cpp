#include <windows.h>
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw

class CVirtualMachine {
public:
    int StackPopVector(float* v);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int VECTORTOSTRING(int commandId, int argumentCount);
};

__declspec(align(16)) struct Vec4f {
    float v[3];
};

#pragma strict_gs_check(on)
#pragma inline_depth(0)
// FUNCTION: 0x006D4F60
int ClientScriptCommand::VECTORTOSTRING(int commandId, int argumentCount)
{
    Vec4f vec;
    vec.v[0] = 0.0;
    vec.v[1] = 0.0;
    vec.v[2] = 0.0;
    std::wstring s;
    if (g_VirtualMachine->StackPopVector(vec.v) == 0)
        return -0x27f;
    ECBase::ECString::Format(&s, (unsigned short*)L"%f, %f, %f", vec.v[0], vec.v[1], vec.v[2]);
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return -0x27e;
    return 0;
}
