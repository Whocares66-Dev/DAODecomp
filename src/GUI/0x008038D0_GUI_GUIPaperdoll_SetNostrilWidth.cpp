// Candidate for 0x008038D0 GUI::GUIPaperdoll::SetNostrilWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x008038D0
void GUI::GUIPaperdoll::SetNostrilWidth(float value)
{
    SliderWeightFromValue(0x1d, &value, false, true);
    unk26C = value;
    QueueMorphUpdate();
}
