// Candidate for 0x00803630 GUI::GUIPaperdoll::SetCheekWidth. Check: python tools/daocheck.py <this file>

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803630
void GUI::GUIPaperdoll::SetCheekWidth(float value)
{
    SliderWeightFromValue(0xf, &value, false, true);
    unk234 = value;
    QueueMorphUpdate();
}
