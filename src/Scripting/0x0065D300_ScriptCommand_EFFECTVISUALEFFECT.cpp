#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPopFloat(float* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetInteger(int a, int b);
    int unk4[9];
};

class CGameEffect : public CDataArrays {
public:
    CGameEffect(int);
    virtual ~CGameEffect();
    static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId);
    int durationType;
    int duration;
    int unk30[5];
    int abilityId;
    int unk48[13];
};

class SEffectsHolder {
public:
    int AddEffect(void* effect);
};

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
        e->duration = (int)dur;
        CGameEffect::SetCreatorFromObjectId(e, creator);
        e->abilityId = abilityId;
        int obj = g_clientExoApp->GetObjectById(objId);
        if (obj != 0) {
            ((SEffectsHolder*)(obj + 0x70))->AddEffect(e);
            return 0;
        }
        delete e;
    }
    return 0;
}

