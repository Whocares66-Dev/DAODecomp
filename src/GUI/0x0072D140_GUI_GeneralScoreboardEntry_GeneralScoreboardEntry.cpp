#include "GUI/GeneralScoreboardEntry.h"

// GeneralScoreboardEntry declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x0072D140 GUI::GeneralScoreboardEntry::~GeneralScoreboardEntry
void EmitGeneralScoreboardEntryDestructor(GUI::GeneralScoreboardEntry* object)
{
    object->GUI::GeneralScoreboardEntry::~GeneralScoreboardEntry();
}
