// Candidate for 0x00803750 GUI::GUIPaperdoll::SetJawWidth. Check: python tools/daocheck.py <this file>

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803750
void GUI::GUIPaperdoll::SetJawWidth(float value)
{
    SliderWeightFromValue(0x15, &value, false, true);
    jawWidth = value;
    QueueMorphUpdate();
}
