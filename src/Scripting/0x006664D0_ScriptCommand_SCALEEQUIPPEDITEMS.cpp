#include <windows.h>

class ScriptBackend {
public:
    void ForScript_ScaleEquippedItems(int level);
};

class CGameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual ScriptBackend* vf4();
};

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SCALEEQUIPPEDITEMS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006664D0
int ScriptCommand::SCALEEQUIPPEDITEMS(int, int)
{
    int level = 0;
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&level) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        if (obj->vf4() != 0)
            obj->vf4()->ForScript_ScaleEquippedItems(level);
    }
    return 0;
}
