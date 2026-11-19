// Candidate for 0x008037E0 GUI::GUIPaperdoll::SetNoseHeight. Check: python tools/daocheck.py <this file>

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x008037E0
void GUI::GUIPaperdoll::SetNoseHeight(float value)
{
    SliderWeightFromValue(0x18, &value, false, true);
    unk258 = value;
    QueueMorphUpdate();
}
