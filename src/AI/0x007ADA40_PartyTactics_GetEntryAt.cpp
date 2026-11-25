#include "ECBase/ECDynArray.h"
#include "PartyTactics.h"
#include "SmartData/Attribute.h"
class PartyTacticEntry;
extern "C" void __cdecl _invalid_parameter_noinfo(void);





typedef ECBase::ECDynArray<PartyTacticEntry*> TacticArray;


// FUNCTION: 0x007ADA40
void* PartyTactics::GetEntryAt(unsigned int index)
{
    PartyTacticEntry* result = 0;
    if (index < tacticsList.GetValueAddress()->size())
        result = (*tacticsList.GetValueAddress())[index];
    return result;
}
