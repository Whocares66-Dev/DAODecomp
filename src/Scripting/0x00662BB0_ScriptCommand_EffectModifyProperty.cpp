#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopFloat(float* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class CDataArrays {
public:
    virtual ~CDataArrays() {}
    void SetInteger(int index, int value);
    void SetFloat(int index, float value);
};

class CGameEffect : public CDataArrays {
public:
    virtual ~CGameEffect() {}
    CGameEffect(int kind);
    static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId);
    int pad[0x1e];
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

class CClientExoApp {
public:
    int pad[0x33];
    CGameObjectArray* gameObjects;
};

extern CClientExoApp* g_clientExoApp;
extern unsigned char DAT_00B59409;

class ScriptCommand {
public:
    int unk0;
    int mode;
    int unk8;
    int EffectModifyProperty(int kind, int unused);
};

// FUNCTION: 0x00662BB0
int ScriptCommand::EffectModifyProperty(int kind, int unused)
{
    int i0;
    float f0;
    int i1;
    float f1;
    int i2;
    float f2;
    int obj;
    CGameEffect* e;

    if (g_pVirtualMachine->StackPopInteger(&i0) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f0) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&i1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&i2) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f2) == 0)
        return -639;

    if (kind == 0x34f)
        e = new CGameEffect(0x422);
    else
        e = new CGameEffect(0x3f4);

    e->SetInteger(0, i0);
    e->SetFloat(0, f0);
    if (i1 > 0) {
        e->SetInteger(1, i1);
        e->SetFloat(1, f1);
        if (i2 > 0) {
            e->SetInteger(2, i2);
            e->SetFloat(2, f2);
        }
    }

    CGameObjectArray* arr = g_clientExoApp->gameObjects;
    if (arr->GetGameObject(unk8, &obj) == DAT_00B59409 && obj != 0)
        CGameEffect::SetCreatorFromObjectId(e, unk8);

    if (g_pVirtualMachine->StackPushEngineStructure(3, (int)e) == 0)
        return -638;
    delete e;
    return 0;
}
