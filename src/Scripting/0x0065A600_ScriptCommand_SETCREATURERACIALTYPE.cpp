#include <windows.h>

class CCCreature {
public:
    char pad0[0x7b0];
    int appearance;
    int GetRacialType();
    void SetRacialType(int race);
    void SetAppearance(int a, int b, int c, int d);
};

class GameObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual CCCreature* GetCreature();
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCREATURERACIALTYPE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065A600
int ScriptCommand::SETCREATURERACIALTYPE(int, int)
{
    int obj;
    int race;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&race) == 0)
        return -639;
    GameObject* o = (GameObject*)g_clientExoApp->GetGameObjectById(obj);
    if (o != 0) {
        CCCreature* c = o->GetCreature();
        if (c != 0) {
            if (race != c->GetRacialType()) {
                c->SetRacialType(race);
                c->SetAppearance(c->appearance, 0, 0, 0);
            }
        }
    }
    return 0;
}
