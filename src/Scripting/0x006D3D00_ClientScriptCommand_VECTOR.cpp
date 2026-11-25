#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

struct Vec3 {
    float x;
    float y;
    float z;
};



// FUNCTION: 0x006D3D00
int ClientScriptCommand::VECTOR(int id, int nArgs)
{
    __declspec(align(16)) Vec3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_VirtualMachine->StackPopFloat(&v.x) != 0) {
        if (g_VirtualMachine->StackPopFloat(&v.y) != 0) {
            if (g_VirtualMachine->StackPopFloat(&v.z) != 0)
                return g_VirtualMachine->StackPushVector((float*)&v) != 0 ? 0 : -0x27e;
        }
    }
    return -0x27f;
}
