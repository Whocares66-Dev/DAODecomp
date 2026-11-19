// Candidate for 0x00803570 GUI::GUIPaperdoll::SetCheekboneDepth.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803570
void GUI::GUIPaperdoll::SetCheekboneDepth(float value)
{
    SliderWeightFromValue(0xb, &value, false, true);
    unk224 = value;
    QueueMorphUpdate();
}
