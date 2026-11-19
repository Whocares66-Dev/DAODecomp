// Candidate for 0x008033C0 GUI::GUIPaperdoll::SetEyeSpacing.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x008033C0
void GUI::GUIPaperdoll::SetEyeSpacing(float value)
{
    SliderWeightFromValue(4, &value, false, true);
    eyeSpacing = value;
    QueueMorphUpdate();
}
