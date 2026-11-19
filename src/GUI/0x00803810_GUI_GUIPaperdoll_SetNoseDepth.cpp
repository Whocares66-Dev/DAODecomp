// Candidate for 0x00803810 GUI::GUIPaperdoll::SetNoseDepth.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803810
void GUI::GUIPaperdoll::SetNoseDepth(float value)
{
    SliderWeightFromValue(0x19, &value, false, true);
    noseDepth = value;
    QueueMorphUpdate();
}
