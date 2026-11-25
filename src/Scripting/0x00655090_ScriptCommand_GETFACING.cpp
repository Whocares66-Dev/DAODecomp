#include "CVirtualMachine.h"
#include <windows.h>

struct Vector3 {
    float x;
    float y;
    float z;
    static float ToAngle(const Vector3& v);
};



class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETFACING(int, int);
};

// FUNCTION: 0x00655090
int ScriptCommand::GETFACING(int, int argc)
{
    volatile float facing = -1.0f;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int dir = 1;
    if (argc > 1 && g_pVirtualMachine->StackPopInteger(&dir) == 0)
        return -639;
    int p = g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        __declspec(align(16)) Vector3 v;
        v.x = *(float*)(p + 0x130);
        v.y = *(float*)(p + 0x134);
        v.z = *(float*)(p + 0x138);
        if (dir == 1)
            v.y = v.y * -1.0;
        facing = Vector3::ToAngle(v);
    }
    return g_pVirtualMachine->StackPushFloat(facing) ? 0 : -638;
}
