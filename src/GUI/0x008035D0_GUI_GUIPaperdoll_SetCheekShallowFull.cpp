// Candidate for 0x008035D0 GUI::GUIPaperdoll::SetCheekShallowFull. Check: python tools/daocheck.py <this file>

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x008035D0
void GUI::GUIPaperdoll::SetCheekShallowFull(float value)
{
    SliderWeightFromValue(0xd, &value, true, true);
    field_0x22C = value;
    QueueMorphUpdate();
}
