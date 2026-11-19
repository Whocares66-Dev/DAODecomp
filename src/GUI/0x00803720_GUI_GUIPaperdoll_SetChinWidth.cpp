// Candidate for 0x00803720 GUI::GUIPaperdoll::SetChinWidth.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803720
void GUI::GUIPaperdoll::SetChinWidth(float value)
{
    SliderWeightFromValue(0x14, &value, false, true);
    chinWidth = value;
    QueueMorphUpdate();
}
