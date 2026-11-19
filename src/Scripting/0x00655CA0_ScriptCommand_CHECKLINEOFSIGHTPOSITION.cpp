#include <windows.h>

struct __declspec(align(16)) Vec3 {
    float x;
    float y;
    float z;
};

class CCArea {
public:
    bool LineOfSight(Vec3* a, Vec3* b, void* c, int d, int e);
};

class CCObject {
public:
    CCArea* Area();
};

class CGameObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual CCObject* v6();
};

class CVirtualMachine {
public:
    int StackPopVector(Vec3* v);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern float g_lineOfSightEyeHeight;

class ScriptCommand {
public:
    int CHECKLINEOFSIGHTPOSITION(int, int);
    int unk0;
    int mode;
    int unk8;
};

// FUNCTION: 0x00655CA0
int ScriptCommand::CHECKLINEOFSIGHTPOSITION(int, int)
{
    Vec3 from;
    Vec3 to;
    from.x = 0.0f;
    from.y = 0.0f;
    from.z = 0.0f;
    to.x = 0.0f;
    to.y = 0.0f;
    to.z = 0.0f;
    int value = 0;
    if (g_pVirtualMachine->StackPopVector(&from) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&to) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetGameObjectById(this->unk8);
    if (obj != 0) {
        if (obj->v6() != 0) {
            CCObject* o = obj->v6();
            CCArea* area = o->Area();
            if (area != 0) {
                from.z = from.z + g_lineOfSightEyeHeight;
                to.z = to.z + g_lineOfSightEyeHeight;
                value = area->LineOfSight(&from, &to, 0, -1, 0x24) ? 1 : 0;
            }
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -638;
}
