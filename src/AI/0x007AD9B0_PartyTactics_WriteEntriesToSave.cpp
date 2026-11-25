#include "PartyTacticEntry.h"
#include "ECBase/ECDynArray.h"
#include "PartyTactics.h"
#include "Gff4/BlockRef.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x007AD9B0 PartyTactics::WriteEntriesToSave.

class PartyTacticEntry;

namespace Gff4 {
}





// FUNCTION: 0x007AD9B0
void PartyTactics::WriteEntriesToSave(Gff4::BlockRef* saveBlock, ECBase::ECDynArray<PartyTacticEntry*>* entryVector)
{
    Gff4::BlockRef list;
    Gff4::BlockRef elem;
    saveBlock->GetStructListField(&list, 0x41b8);
    if (list.block != 0) {
        ECBase::ECDynArray<PartyTacticEntry*>& ev = *entryVector;
        unsigned int count = ev.size();
        list.ResizeList(count);
        for (unsigned int index = 0; index < count; ++index) {
            list.GetStructListElement(&elem, index);
            (ev[index])->WriteToSave(&elem);
        }
    }
}
