#include <windows.h>

class ObjA {
public:
    char pad0[0x2a8];
    int f2a8;
};

class ObjB {
public:
    char pad0[0x3c4];
    int f3c4;
};

class ObjC {
public:
    char pad0[0x390];
    int f390;
};

class GameObject {
public:
    virtual int vf00();
    virtual int vf04();
    virtual ObjB* vf08();
    virtual int vf0C();
    virtual int vf10();
    virtual int vf14();
    virtual ObjA* vf18();
    virtual ObjC* vf1C();
    int pad4[4];
    unsigned char type;
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPushEngineStructure(int a, int b);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETCURRENTEVENT(int, int);
    int unk0;
    int mode;
    int unk8;
};

// FUNCTION: 0x00658210
int ScriptCommand::GETCURRENTEVENT(int, int)
{
    int target = 0;
    GameObject* obj = g_clientExoApp->GetGameObjectById(unk8);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            ObjA* p = obj->vf18();
            if (p != 0)
                target = p->f2a8;
        }
        else if (obj->type == 4) {
            ObjB* p = obj->vf08();
            if (p != 0)
                target = p->f3c4;
        }
        else if (obj->type == 3) {
            ObjC* p = obj->vf1C();
            if (p != 0)
                target = p->f390;
        }
    }
    return g_pVirtualMachine->StackPushEngineStructure(0, target) != 0 ? 0 : -638;
}
