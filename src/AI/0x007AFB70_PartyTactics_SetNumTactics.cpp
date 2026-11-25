#include "PartyTactics.h"

// FUNCTION: 0x007AFB70
void PartyTactics::SetNumTactics(unsigned count)
{
    unsigned n = count;
    ResizeEntries(tacticsList.GetValueAddress(), n);
    unsigned i = 0;
    while (i < customPresets.InlineSize()) {
        ResizeEntries(&customPresets[i], n);
        ++i;
    }
}
