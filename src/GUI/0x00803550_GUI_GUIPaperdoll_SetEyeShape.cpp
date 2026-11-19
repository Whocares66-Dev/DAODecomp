// Candidate for 0x00803550 GUI::GUIPaperdoll::SetEyeShape. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x00803550
void GUI::GUIPaperdoll::SetEyeShape(float value)
{
    unk220 = value;
    QueueMorphUpdate();
}
