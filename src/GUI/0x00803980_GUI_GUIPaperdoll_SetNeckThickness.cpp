// Candidate for 0x00803980 GUI::GUIPaperdoll::SetNeckThickness. Check: python tools/daocheck.py <this file>

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803980
void GUI::GUIPaperdoll::SetNeckThickness(float value)
{
    SliderWeightFromValue(0x21, &value, false, true);
    unk27C = value;
    QueueMorphUpdate();
}
