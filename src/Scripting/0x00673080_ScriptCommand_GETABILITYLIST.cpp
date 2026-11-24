#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"
// out of line in the exe (0x005AE960)
namespace std {
template<> void vector<int>::resize(size_type newSize);
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushArray(const ScriptArray* array);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCCreatureStats {
public:
    void GetAbilityList(ECBase::ECDynArray<unsigned int>* abilities, int a, int b);
};

class CCCreature {
public:
    CCCreatureStats* GetStats();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETABILITYLIST(int, int);
};

// FUNCTION: 0x00673080
int ScriptCommand::GETABILITYLIST(int, int)
{
    unsigned int objId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    int b = 0;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(objId);
    ECBase::ECDynArray<unsigned int> abilities;
    if (creature) {
        CCCreatureStats* stats = creature->GetStats();
        if (stats)
            stats->GetAbilityList(&abilities, a, b);
    }
    ECBase::ECDynArray<int> scriptValues;
    scriptValues.resize(abilities.size());
    for (unsigned int i = 0; i < abilities.size(); ++i)
        scriptValues[i] = abilities[i];
    ScriptArray* param = new ScriptArray(&scriptValues);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return -638;
    delete param;
    return 0;
}
