#include "Math/Vector3.h"
#include "CClientExoApp.h"
#include "CCObject.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>




extern CClientExoApp* g_clientExoApp;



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
    CCObject* p = g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        __declspec(align(16)) Vector3 v;
        v.x = p->orientation.x;
        v.y = p->orientation.y;
        v.z = p->orientation.z;
        if (dir == 1)
            v.y = v.y * -1.0;
        facing = Vector3::ToAngle(v);
    }
    return g_pVirtualMachine->StackPushFloat(facing) ? 0 : -638;
}
