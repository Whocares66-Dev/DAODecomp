// Candidate for 0x00803360 GUI::GUIPaperdoll::SetMouthWidth.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803360
void GUI::GUIPaperdoll::SetMouthWidth(float value)
{
    SliderWeightFromValue(2, &value, false, true);
    mouthWidth = value;
    QueueMorphUpdate();
}
