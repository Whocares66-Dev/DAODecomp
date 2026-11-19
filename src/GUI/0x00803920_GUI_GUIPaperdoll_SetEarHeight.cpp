// Candidate for 0x00803920 GUI::GUIPaperdoll::SetEarHeight.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803920
void GUI::GUIPaperdoll::SetEarHeight(float value)
{
    SliderWeightFromValue(0x1f, &value, false, true);
    earHeight = value;
    QueueMorphUpdate();
}
