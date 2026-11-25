#include "CVirtualMachine.h"
#include <windows.h>

class CCObject;

__declspec(align(16)) class Vector3 {
public:
    float x;
    float y;
    float z;
    static void FromAngle(float* out, float angle);
};

void __cdecl SetFacing(CCObject* param_1, Vector3* param_2);



class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETFACING(int, int);
};

// FUNCTION: 0x006551D0
int ScriptCommand::SETFACING(int, int argc)
{
    int flag;
    float angle;
    int obj;
    Vector3 v;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&angle) == 0)
        return -639;
    flag = 1;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    Vector3::FromAngle(&v.x, angle);
    if (flag == 1)
        v.y = v.y * -1.0;
    CCObject* o = (CCObject*)g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        SetFacing(o, &v);
    return 0;
}
