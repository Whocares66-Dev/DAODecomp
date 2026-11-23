#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    int StackPopVector(float* v);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int VECTORTOSTRING(int, int);
};

__declspec(align(16)) struct Vec4f {
    float v[3];
};

#pragma strict_gs_check(on)
// FUNCTION: 0x0064F9D0
int ScriptCommand::VECTORTOSTRING(int, int)
{
    Vec4f vec;
    vec.v[0] = 0.0;
    vec.v[1] = 0.0;
    vec.v[2] = 0.0;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopVector(vec.v) == 0)
        return -0x27f;
    ECBase::ECString::Format(&s, (unsigned short*)L"%f %f %f", vec.v[0], vec.v[1], vec.v[2]);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -0x27e;
    return 0;
}
