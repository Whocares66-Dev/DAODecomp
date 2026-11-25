#include "SaveEntry.h"
#include "PartyTacticEntry.h"
#include "ECBase/ECDynArray.h"
#include "PartyTactics.h"
#include "Gff4/BlockRef.h"
extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Gff4 {
}






// FUNCTION: 0x007AF420
void PartyTactics::ReadEntriesFromSave(void* saveBlock, ECBase::ECDynArray<PartyTacticEntry*>* entryVector)
{
    SaveEntry entry;
    Gff4::BlockRef list;
    SaveEntry elem;

    ((Gff4::BlockRef*)saveBlock)->GetStructListField(&list, 0x41b8);
    if (list.block != 0) {
        entry.a = 0;
        entry.b = 0;
        entry.c = 0;
        unsigned int n = list.GetListCount();
        ResizeEntries(entryVector, n);
        for (unsigned int index = 0; index < n; ++index) {
            SaveEntry* src = (SaveEntry*)list.GetStructListElement(&elem, index);
            entry.a = src->a;
            entry.b = src->b;
            entry.c = src->c;
            if (entry.a != 0) {
                (*entryVector)[index]->ReadFromSave(&entry);
            }
        }
    }
}
