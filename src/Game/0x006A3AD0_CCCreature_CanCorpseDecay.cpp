#include "CCParty.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
#include "ScriptVariableTable.h"
// Candidate for 0x006A3AD0 CCCreature::CanCorpseDecay.





extern CClientExoApp* g_clientExoApp;



class CreaturePool;

struct LocalIntKey {
    int a;
    int b;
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

