// Candidate for 0x00803420 GUI::GUIPaperdoll::SetEyeSize.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803420
void GUI::GUIPaperdoll::SetEyeSize(float value)
{
    SliderWeightFromValue(6, &value, false, true);
    eyeSize = value;
    QueueMorphUpdate();
}
