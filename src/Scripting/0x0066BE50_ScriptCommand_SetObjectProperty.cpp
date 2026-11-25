#include "SmartData/Attribute.h"
#include "ScriptVariableTable.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCCreature;
class CCItem;
class CCCreatureStats;
class CreatureProperties;
class ScriptVariableTable;



class CCObject;

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3();
    virtual CCCreature* vf4();
    virtual CCItem* vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void* vf9();
    void SetObjectInteractive(unsigned char value);
};

class CCItem {
public:
    char pad0[0x4b0];
    bool droppable;
    void SetDamaged(int damaged);
};

class CreatureProperties {
public:
    void ResetToDefaults();
};

class CCCreatureStats {
public:
    char pad0[0x190];
    void SetQuickslotBar(int bar);
    void SetQuickbarLocked(unsigned char locked);
};



class CCCreature {
public:
    char pad0[0x770];
    void* physicsController;
    char pad1[0x7c4 - 0x774];
    char pad2[0xb94 - 0x7c4];
    int trackable;
    char pad3[0xc70 - 0xb98];
    int itemConditionResult;
    void SetLookAtEnabled(bool enabled);
    void SetStealthEnabled(int enabled);
    void SetIsStatue(bool on);
    void SetGhost(int ghost);
    void CreatePhysicsController(float unusedA, float unusedB);
    void SetControllerInteractionCount(unsigned char count);
    void DestroyPhysicsController();
    void SetDecayDelay(int delay);
};



// FUNCTION: 0x0066BE50
int ScriptCommand::SetObjectProperty(int param_1, int param_2)
{
    int local_10 = 0;
    unsigned int local_c[3];
    if (g_pVirtualMachine->StackPopObject((int *)&local_c[0]) == 0)
        return -639;
    if (param_2 > 1 && g_pVirtualMachine->StackPopInteger(&local_10) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(local_c[0]);
    if (obj == 0)
        return 0;
    {
        CCCreature* creature = obj->vf4();
        if (creature != 0) {
            switch (param_1) {
            case 0x148:
                ((SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 0x7c4))->Get()->SetQuickslotBar(local_10);
                return 0;
            case 0x149:
                ((SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 0x7c4))->Get()->SetQuickbarLocked(0 < local_10);
                return 0;
            case 0x14d:
                ((CreatureProperties*)((char*)((SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 0x7c4))->Get() + 0x190))->ResetToDefaults();
                return 0;
            case 0x282:
                creature->SetIsStatue(local_10 != 0);
                return 0;
            case 0x283:
                creature->SetGhost(local_10);
                return 0;
            case 0x2f6:
                creature->SetStealthEnabled(local_10);
                return 0;
            case 0x325:
                creature->SetLookAtEnabled(local_10 != 0);
                return 0;
            case 0x2fc:
                creature->trackable = local_10;
                return 0;
            case 0x32d:
                creature->itemConditionResult = local_10;
                return 0;
            case 0x347:
                local_c[1] = 0;
                local_c[2] = 0xb;
                ((ScriptVariableTable*)((char*)creature + 0x2e0))
                    ->ForScript_SetLocalInt((const ScriptVariableKey *)&local_c[1], local_10 == 0, 0, true);
                if (local_10 != 0) {
                    if (creature->physicsController == 0)
                        creature->CreatePhysicsController(-1.0f, -1.0f);
                    creature->SetControllerInteractionCount(1);
                    return 0;
                }
                creature->DestroyPhysicsController();
                creature->SetControllerInteractionCount(0);
                return 0;
            }
        }
        CCItem* item = obj->vf5();
        if (item != 0) {
            switch (param_1) {
            case 0x128:
                item->droppable = local_10 != 0;
                return 0;
            case 0x285:
                item->SetDamaged(local_10);
                return 0;
            }
        }
        void* p = obj->vf3();
        if (p != 0 && param_1 == 0x14f) {
            *(int*)((char*)p + 0x4dc) = local_10;
            return 0;
        }
        p = obj->vf9();
        if (p == 0 || param_1 != 0x2ba) {
            if (param_1 == 0x2a4) {
                obj->SetObjectInteractive(local_10 != 0);
            }
        } else if (*(int*)((char*)p + 0x600) != 0) {
            unsigned int cid = *(unsigned int*)((char*)p + 0x664);
            CCCreature* c2 = g_clientExoApp->GetCreatureById(cid);
            if (c2 != 0) {
                c2->SetDecayDelay(local_10);
                return 0;
            }
        }
    }
    return 0;
}
