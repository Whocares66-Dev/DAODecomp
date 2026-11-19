// Candidate for 0x00803660 GUI::GUIPaperdoll::SetBrowDepth. Check: python tools/daocheck.py <this file>

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803660
void GUI::GUIPaperdoll::SetBrowDepth(float value)
{
    SliderWeightFromValue(0x10, &value, false, true);
    unk238 = value;
    QueueMorphUpdate();
}
