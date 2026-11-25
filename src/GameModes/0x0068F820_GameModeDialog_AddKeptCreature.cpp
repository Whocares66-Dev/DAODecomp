// Candidate for 0x0068F820 GameModeDialog::AddKeptCreature. Check: python tools/daocheck.py <this file>

#include <vector>
#include "GameModeDialog.h"



// FUNCTION: 0x0068F820
void GameModeDialog::AddKeptCreature(unsigned int creatureId)
{
    keptCreatures.push_back(creatureId);
}
