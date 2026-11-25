#include "PartyTactics.h"

// out of line in the exe: std::vector<unsigned int>::size 0x0067D390, one folded body for 4-byte elements
template<> std::vector<PartyTacticEntry*>::size_type std::vector<PartyTacticEntry*>::size() const;

// FUNCTION: 0x007AD070
void PartyTactics::RefreshAllItems(bool flag)
{
    ECBase::ECDynArray<PartyTacticEntry*>* list = tacticsList.GetValueAddress();
    unsigned int i = 0;
    if (list->size() > 0) {
        do {
            PartyTacticEntry** pp = &(*list)[i];
            (*pp)->RefreshItem(flag);
            ++i;
        } while (i < list->size());
    }
}
