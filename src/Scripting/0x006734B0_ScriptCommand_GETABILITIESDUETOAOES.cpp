#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"

// out of line in the exe (0x0049D170)
namespace std {
template<> void vector<int>::push_back(const int& value);
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* id);
    int StackPushArray(const ScriptArray* array);
};

class CCAreaOfEffectObject {
public:
    char pad0[0x4d4];
    int abilityId;  // +0x4D4
};

class CCCreature {
public:
    char pad0[0xba8];
    ECBase::ECDynArray<unsigned int> triggerSet;  // +0xBA8: the areas of effect the creature is in
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
    CCAreaOfEffectObject* GetAreaOfEffectObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETABILITIESDUETOAOES(int, int);
};

// FUNCTION: 0x006734B0
int ScriptCommand::GETABILITIESDUETOAOES(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(id);
    ECBase::ECDynArray<int> list;
    if (creature != 0) {
        ECBase::ECDynArray<unsigned int>* triggers = &creature->triggerSet;
        if (triggers != 0) {
            for (unsigned int i = 0; i < triggers->size(); ++i) {
                CCAreaOfEffectObject* aoe = g_clientExoApp->GetAreaOfEffectObjectById(*triggers->GetOrDefault(i));
                int ability;
                if (aoe != 0 && (ability = aoe->abilityId) != 0)
                    list.push_back(ability);
            }
        }
    }
    ScriptArray* param = new ScriptArray(&list);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return -638;
    delete param;
    return 0;
}
