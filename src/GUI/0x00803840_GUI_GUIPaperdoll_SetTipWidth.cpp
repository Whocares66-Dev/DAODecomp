// Candidate for 0x00803840 GUI::GUIPaperdoll::SetTipWidth. Check: python tools/daocheck.py <this file>

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803840
void GUI::GUIPaperdoll::SetTipWidth(float value)
{
    SliderWeightFromValue(0x1a, &value, false, true);
    tipWidth = value;
    QueueMorphUpdate();
}
