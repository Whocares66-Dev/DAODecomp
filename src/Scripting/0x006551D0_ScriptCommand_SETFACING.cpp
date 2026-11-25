#include "Math/Vector3.h"
#include "CClientExoApp.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCObject;

void __cdecl SetFacing(CCObject* param_1, Vector3* param_2);



extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006551D0
int ScriptCommand::SETFACING(int, int argc)
{
    int flag;
    float angle;
    int obj;
    __declspec(align(16)) Vector3 v;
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
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        SetFacing(o, &v);
    return 0;
}
