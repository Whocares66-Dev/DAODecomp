// Candidate for 0x00803300 GUI::GUIPaperdoll::SetMouthHeight. Check: python tools/daocheck.py <this file>

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803300
void GUI::GUIPaperdoll::SetMouthHeight(float value)
{
    SliderWeightFromValue(0, &value, false, true);
    mouthHeight = value;
    QueueMorphUpdate();
}
