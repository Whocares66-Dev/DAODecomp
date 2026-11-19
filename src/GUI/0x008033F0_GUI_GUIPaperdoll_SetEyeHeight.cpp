// Candidate for 0x008033F0 GUI::GUIPaperdoll::SetEyeHeight.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x008033F0
void GUI::GUIPaperdoll::SetEyeHeight(float value)
{
    SliderWeightFromValue(5, &value, false, true);
    eyeHeight = value;
    QueueMorphUpdate();
}
