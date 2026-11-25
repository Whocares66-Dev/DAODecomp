// Candidate for 0x0072D970 GUI::GUIGeneralScoreboard::Clone.

#include "GUI/GUIScene.h"
#include "GUI/GUIGeneralScoreboard.h"


// FUNCTION: 0x0072D970
SmartData::SmartObject* GUI::GUIGeneralScoreboard::Clone()
{
    return new GUIGeneralScoreboard(*this);
}
