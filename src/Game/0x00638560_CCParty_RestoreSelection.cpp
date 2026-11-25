// Candidate for 0x00638560 CCParty::RestoreSelection.

#include "CCParty.h"


// FUNCTION: 0x00638560
void CCParty::RestoreSelection()
{
    if (this->controlledIdAcrossLoad != 0xffffffff) {
        this->SetSelection(this->controlledIdAcrossLoad, 0, 1);
    }
}
