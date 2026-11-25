// best attempt, score 0 (0 = match), terra, from a run that did not finish (no-result: rate limited: codex usage limit: The candidate now matches through the deletion loop and most of the storage cleanup. Th)
#include "ECBase/ECDynArray.h"
#include "CreatureProperty.h"

// FUNCTION: 0x00796940
void ECBase::ECDynArray<CreatureProperty*>::DeleteAllVirtual(unsigned char freeStorage)
{
 unsigned int count = this->size();
 for (unsigned int i = 0; i < count; ++i) delete this->ElementAt(i);
 if (freeStorage) {
   this->clear();
   std::vector<CreatureProperty*>().swap(*this);
 } else this->resize(0, 0);
}



