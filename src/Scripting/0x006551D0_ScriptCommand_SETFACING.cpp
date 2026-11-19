#include <windows.h>

class CCObject;

__declspec(align(16)) class Vector3 {
public:
    float x;
    float y;
    float z;
    static void FromAngle(float* out, float angle);
};

class ScriptBackend {
public:
    static void SetFacing(CCObject* param_1, Vector3* param_2);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopFloat(float* value);
    int StackPopInteger(int* value);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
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
    unsigned int obj;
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
        ScriptBackend::SetFacing(o, &v);
    return 0;
}
