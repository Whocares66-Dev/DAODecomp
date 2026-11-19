// Candidate for 0x00803390 GUI::GUIPaperdoll::SetOverbiteUnderbite.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803390
void GUI::GUIPaperdoll::SetOverbiteUnderbite(float value)
{
    SliderWeightFromValue(3, &value, false, true);
    field_0x204 = value;
    QueueMorphUpdate();
}
