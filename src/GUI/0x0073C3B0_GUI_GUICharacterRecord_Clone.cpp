// Candidate for 0x0073C3B0 GUI::GUICharacterRecord::Clone.

#include "GUI/GUICharacterRecord.h"


// FUNCTION: 0x0073C3B0
SmartData::SmartObject* GUI::GUICharacterRecord::Clone()
{
    return new GUICharacterRecord(this);
}
