// Supplement the static helper declaration without changing the verified layout.
#define SetCreator(id) SetCreator(id); static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId)
#include "SEffectsHolder.h"
#undef SetCreator

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPopFloat(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

void* operator_new(unsigned int size);

class ScriptCommand {
public:
    int EFFECTVISUALEFFECT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065D300
int ScriptCommand::EFFECTVISUALEFFECT(int, int)
{
    unsigned char durBytes[4];
    int value;
    float f;
    int abilityId;
    int creator;
    int objId;
    if (g_pVirtualMachine->StackPopObject(&creator) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)durBytes) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&abilityId) == 0)
        return -639;
    CGameEffect* e = new CGameEffect(4);
    if (e != 0) {
        e->durationType = durBytes[0];
        e->SetInteger(0, value);
        unsigned int dur;
        dur = (unsigned int)(f * 1000.0);
        *(int*)((char*)e + 0x2c) = (int)dur; // duration
        CGameEffect::SetCreatorFromObjectId(e, creator);
        *(int*)((char*)e + 0x44) = abilityId;
        int obj = g_clientExoApp->GetObjectById(objId);
        if (obj != 0) {
            ((SEffectsHolder*)(obj + 0x70))->AddEffect(e);
            return 0;
        }
        // Invoke the scalar deleting destructor in the runtime vtable.
        (**(void (__thiscall***)(CGameEffect*, unsigned int))e)(e, 1);
    }
    return 0;
}

