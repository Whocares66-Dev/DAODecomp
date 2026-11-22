#include <windows.h>
#undef GetObject

class CGameEffect {
public:
    virtual ~CGameEffect();
    CGameEffect(const CGameEffect& other);
    int pad0[7];
    int id;
    int effectType;
    int pad1[(0x7c - 0x28) / 4];
};

class CDataArrays {
public:
    int GetObject(unsigned int index);
};

class CCCombatData {
public:
    void StoreImpactEffect(CGameEffect* effect);
};

class CCObject {
public:
    int GetCurrentCommand();
};

class CCCreature : public CCObject {
public:
    int* GetMainHandAttackRecord();
    int* GetOffHandAttackRecord();
    int pad0[0xc60 / 4];
    CCCombatData* combatData;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopInteger(int* out);
    int StackPopEngineStructure(int type, CGameEffect** out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETATTACKRESULT(int, int);
};

// FUNCTION: 0x0065DE40
int ScriptCommand::SETATTACKRESULT(int, int)
{
    unsigned int creatureId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&creatureId) == 0)
        return -639;
    int resultMain = 0;
    if (g_pVirtualMachine->StackPopInteger(&resultMain) == 0)
        return -639;
    CGameEffect* effectMain = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(3, &effectMain) == 0)
        return -639;
    int resultOff = 0;
    if (g_pVirtualMachine->StackPopInteger(&resultOff) == 0)
        return -639;
    CGameEffect* effectOff = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(3, &effectOff) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0) {
        int cmd = creature->GetCurrentCommand();
        int obj = 0;
        CDataArrays* array = 0;
        if (cmd != 0 && (array = *(CDataArrays**)(cmd + 4), (obj = array->GetObject(0)) != -1)) {
            int* rec = creature->GetMainHandAttackRecord();
            rec[1] = obj;
            rec[0] = resultMain;
            if (resultMain != 3 && effectMain != 0 && effectMain->effectType != 0) {
                int id = effectMain->id;
                rec[2] = id;
                CGameEffect* e = new CGameEffect(*effectMain);
                creature->combatData->StoreImpactEffect(e);
            }
            rec = creature->GetOffHandAttackRecord();
            rec[1] = obj;
            rec[0] = resultOff;
            if (resultOff != 3 && effectOff != 0 && effectOff->effectType != 0) {
                int id = effectOff->id;
                rec[2] = id;
                CGameEffect* e = new CGameEffect(*effectOff);
                creature->combatData->StoreImpactEffect(e);
            }
        }
    }
    if (effectMain != 0)
        delete effectMain;
    if (effectOff != 0)
        delete effectOff;
    return 0;
}

