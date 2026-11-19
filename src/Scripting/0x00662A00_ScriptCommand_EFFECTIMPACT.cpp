#include <windows.h>
#include <new>

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetFloat(int index, float value);
    void SetObject(int index, int value);
    void SetInteger(int index, int value);
};

class CGameEffect : public CDataArrays {
public:
    CGameEffect(int flags);
    static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId);
    int pad[(0x7c - 4) / 4];
};

class CVirtualMachine {
public:
    int StackPopFloat(float* value);
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, int b);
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

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern bool DAT_00B59409;

class ScriptCommand {
public:
    int EFFECTIMPACT(int, int);
    int unk0;
    int unk4;
    int mode;
};

// FUNCTION: 0x00662A00
int ScriptCommand::EFFECTIMPACT(int, int)
{
    float f;
    int obj;
    int i0;
    int i1;
    int i2;
    int found;
    if (!g_pVirtualMachine->StackPopFloat(&f))
        return -639;
    if (!g_pVirtualMachine->StackPopObject(&obj))
        return -639;
    if (!g_pVirtualMachine->StackPopInteger(&i0))
        return -639;
    if (!g_pVirtualMachine->StackPopInteger(&i1))
        return -639;
    if (!g_pVirtualMachine->StackPopInteger(&i2))
        return -639;
    CGameEffect* effect = new CGameEffect(0x400);
    effect->SetFloat(0, f);
    effect->SetObject(0, obj);
    effect->SetInteger(0, i0);
    effect->SetInteger(1, i1);
    effect->SetInteger(2, i2);
    CGameObjectArray* objects = g_clientExoApp->stubObject;
    bool bVar = objects->GetGameObject(mode, &found);
    if (bVar == DAT_00B59409 && found != 0)
        CGameEffect::SetCreatorFromObjectId(effect, mode);
    if (!g_pVirtualMachine->StackPushEngineStructure(3, (int)effect))
        return -638;
    if (effect)
        delete effect;
    return 0;
}
