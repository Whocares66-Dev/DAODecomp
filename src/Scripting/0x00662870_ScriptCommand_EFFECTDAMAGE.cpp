#include <windows.h>

class CVirtualMachine {
public:
    int StackPopFloat(float* value);
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class CDataArrays {
public:
    virtual ~CDataArrays();
    char pad0[0x78];
    void SetFloat(int index, float value);
    void SetInteger(int index, int value);
};

class CGameEffect : public CDataArrays {
public:
    CGameEffect(int kind);
    static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId);
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;
};

extern CClientExoApp* g_clientExoApp;
extern bool DAT_00B59409;

class ScriptCommand {
public:
    int EFFECTDAMAGE(int, int);
    int unk0;
    int mode;
    int unk8;
};

// FUNCTION: 0x00662870
int ScriptCommand::EFFECTDAMAGE(int, int)
{
    int a;
    int b;
    int c;
    float damage;
    int obj;
    a = 0;
    b = 0;
    c = 0;
    if (g_pVirtualMachine->StackPopFloat(&damage) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;
    CGameEffect* effect = new CGameEffect(0x3f5);
    effect->SetFloat(0, damage);
    effect->SetInteger(0, a);
    effect->SetInteger(1, b);
    effect->SetInteger(2, c);
    CGameObjectArray* objects = g_clientExoApp->stubObject;
    bool found = objects->GetGameObject(unk8, &obj);
    if ((found == DAT_00B59409) && obj != 0)
        CGameEffect::SetCreatorFromObjectId(effect, unk8);
    if (g_pVirtualMachine->StackPushEngineStructure(3, (int)effect) == 0)
        return -638;
    if (effect != 0)
        delete effect;
    return 0;
}


