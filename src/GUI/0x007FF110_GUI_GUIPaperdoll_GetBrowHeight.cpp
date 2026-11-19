// Candidate for 0x007FF110 GUI::GUIPaperdoll::GetBrowHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF110
float GUI::GUIPaperdoll::GetBrowHeight()
{
    return SliderValueFromWeight(0x11, unk23C, false, true);
}
