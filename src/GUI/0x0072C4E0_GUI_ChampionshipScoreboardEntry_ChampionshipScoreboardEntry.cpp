#include "GUI/ChampionshipScoreboardEntry.h"

// ChampionshipScoreboardEntry declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x0072C4E0 GUI::ChampionshipScoreboardEntry::~ChampionshipScoreboardEntry
void EmitChampionshipScoreboardEntryDestructor(GUI::ChampionshipScoreboardEntry* object)
{
    object->GUI::ChampionshipScoreboardEntry::~ChampionshipScoreboardEntry();
}
