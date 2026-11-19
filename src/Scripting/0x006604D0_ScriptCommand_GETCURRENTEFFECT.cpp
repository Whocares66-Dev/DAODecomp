#include <windows.h>

class CScriptEvent {
public:
    char pad0[0x20];
    int type;
    unsigned int GetIntegerAt(unsigned int index);
};

class GameObject {
public:
    virtual void* vf00();
    virtual void* vf04();
    virtual void* vf08();
    virtual void* vf0C();
    virtual void* vf10();
    virtual void* vf14();
    virtual void* vf18();
    virtual void* vf1C();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    char type14;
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
    int GETCURRENTEFFECT(int, int);
    int unk0;
    int mode;
    int objectId;
};

// FUNCTION: 0x006604D0
int ScriptCommand::GETCURRENTEFFECT(int, int)
{
    unsigned int b = 0;
    CScriptEvent* ev = 0;
    GameObject* o = g_clientExoApp->GetGameObjectById(objectId);
    if (o == 0)
        goto done;
    if (o->vf18() != 0) {
        void* p = o->vf18();
        if (p == 0)
            goto done;
        ev = *(CScriptEvent**)((char*)p + 0x2a8);
    } else {
        if (o->type14 == 4) {
            void* p = o->vf08();
            if (p == 0)
                goto done;
            ev = *(CScriptEvent**)((char*)p + 0x3c4);
        } else {
            if (o->type14 != 3)
                goto done;
            void* p = o->vf1C();
            if (p == 0)
                goto done;
            ev = *(CScriptEvent**)((char*)p + 0x390);
        }
    }
    if (ev != 0) {
        int t = ev->type;
        if (t == 0x21 || t == 0x22)
            b = ev->GetIntegerAt(0);
    }
done:
    int r = g_pVirtualMachine->StackPushEngineStructure(3, b);
    return r ? 0 : -638;
}
