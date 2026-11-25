// Candidate for 0x0071F8F0 GUI::GUICredits::Clone.

#include "GUI/GUICredits.h"


// FUNCTION: 0x0071F8F0
SmartData::SmartObject* GUI::GUICredits::Clone()
{
    return new GUICredits(*this);
}
