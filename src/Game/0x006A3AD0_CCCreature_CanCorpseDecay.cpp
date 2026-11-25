#include "SmartData/Attribute.h"
#include "ScriptVariableTable.h"
// Candidate for 0x006A3AD0 CCCreature::CanCorpseDecay.



class CCParty {
public:
    int IsInPartyPool(unsigned int value);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;



class CreaturePool;

struct LocalIntKey {
    int a;
    int b;
};

class CCCreature {
public:
    char pad0[0xB60];
    CreaturePool* creaturePoolRef;   // 0xB60
    char pad1[0xBD4 - 0xB64];
    int combatantType;                // 0xBD4
    int canDiePermanently;            // 0xBD8
    char pad2[0xC8C - 0xBDC];
    bool decayDelaySet;               // 0xC8C

    int GetDecayBehaviour();
    bool CanCorpseDecay();
};

__forceinline int GetLocal(ScriptVariableTable* sb) { LocalIntKey key = {0, 4}; return sb->ForScript_GetLocalInt((const ScriptVariableKey *)&key); }

// FUNCTION: 0x006A3AD0
bool CCCreature::CanCorpseDecay()
{
    if (!decayDelaySet) {
        if ((!canDiePermanently || creaturePoolRef) && !combatantType &&
            (!g_clientExoApp->GetParty() || !g_clientExoApp->GetParty()->IsInPartyPool(((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 4))->Get()))) {
            ScriptVariableTable* sb = (ScriptVariableTable*)((char*)this + 0x2e0);
            if (!sb || GetLocal(sb) <= 0) {
                int behaviour = GetDecayBehaviour();
                return behaviour == 0 || behaviour == 3;
            }
        }
        return false;
    }
    return true;
}

