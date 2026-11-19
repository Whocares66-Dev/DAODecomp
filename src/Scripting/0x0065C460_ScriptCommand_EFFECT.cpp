#include <windows.h>

class CGameEffect {
public:
    CGameEffect(int creatorOrType);
    virtual ~CGameEffect();
    char pad[0x78];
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
extern bool g_flag59409;

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, void* b);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int EFFECT(int, int);
    int unk0;
    int unk4;
    int objectId;
};

// FUNCTION: 0x0065C460
int ScriptCommand::EFFECT(int, int)
{
    int type = 0;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return -639;
    CGameEffect* effect = new CGameEffect(type);
    int obj;
    CGameObjectArray* arr = g_clientExoApp->stubObject;
    bool ok = arr->GetGameObject(objectId, &obj);
    if (ok == g_flag59409 && obj != 0)
        CGameEffect::SetCreatorFromObjectId(effect, objectId);
    if (g_pVirtualMachine->StackPushEngineStructure(3, effect) == 0)
        return -638;
    if (effect != 0)
        delete effect;
    return 0;
}
