#include "ECBase/ECDynArray.h"
#include "PartyTactics.h"
#include <vector>
#include "PartyTacticEntry.h"

template<> void std::vector<PartyTacticEntry*>::resize(unsigned);

// FUNCTION: 0x007AF2E0
void PartyTactics::ResizeEntries(ECBase::ECDynArray<PartyTacticEntry*>* entries, unsigned n)
{
 unsigned old = entries->size();
 for (unsigned i=n; i<old; ++i) {
  if ((*entries)[i]) {
   delete (*entries)[i];
   (*entries)[i] = 0;
  }
 }
 entries->resize(n);
 for (unsigned j=old; j<n; ++j) {
  (*entries)[j] = new PartyTacticEntry;
 }
}

