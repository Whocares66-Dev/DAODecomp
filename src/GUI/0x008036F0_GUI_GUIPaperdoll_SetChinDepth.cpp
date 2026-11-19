// Candidate for 0x008036F0 GUI::GUIPaperdoll::SetChinDepth.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x008036F0
void GUI::GUIPaperdoll::SetChinDepth(float value)
{
    SliderWeightFromValue(0x13, &value, false, true);
    chinDepth = value;
    QueueMorphUpdate();
}
