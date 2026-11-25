#include "PartyTacticEntry.h"
#include "ECBase/ECDynArray.h"
#include "Stub.h"
#include "PartyTactics.h"
#include "SmartData/Attribute.h"
#include "CRules.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo(void);
// Candidate for 0x007B0170 PartyTactics::HandleMessage_ValidateActionMessage.












extern CRules* g_rules;



__forceinline PartyTacticEntry** ElementAt(void* list, unsigned int idx)
{
    return &(*(ECBase::ECDynArray<PartyTacticEntry*>*)list)[idx];
}

// FUNCTION: 0x007B0170
bool PartyTactics::HandleMessage_ValidateActionMessage(void* message)
{
    void* pvVar1 = message;
    void* pvVar3 = tacticsList.GetValueAddress();
    int local_8 = 0;
    PartyTacticEntry** piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
    int iVar4 = (*piVar5)->condition.Get();
    C2DASource* table = g_rules->gdaStore->FindTable(0x89);
    if (table != 0) {
        table->GetIntByRowId(iVar4, 0x56bb2ec7, &local_8);
    }
    if (!PartyTactics::IsCommandValid(ownerId,
        (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->target.Get(), local_8,
        (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->command.Get(),
        (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->commandParam.Get(),
        (*ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]))->commandItem.Get())) {
        piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
        (*piVar5)->command.Set(0);
        piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
        (*piVar5)->commandParam.Set(0);
        piVar5 = ElementAt(pvVar3, ((unsigned int*)pvVar1)[1]);
        (*piVar5)->commandItem.Set(-1);
    }
    return true;
}
