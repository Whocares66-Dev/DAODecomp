// Candidate for 0x00803600 GUI::GUIPaperdoll::SetCheekboneHeight.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803600
void GUI::GUIPaperdoll::SetCheekboneHeight(float value)
{
    SliderWeightFromValue(0xe, &value, false, true);
    cheekboneHeight = value;
    QueueMorphUpdate();
}
