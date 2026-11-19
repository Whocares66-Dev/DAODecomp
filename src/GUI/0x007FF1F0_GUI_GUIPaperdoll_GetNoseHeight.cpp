// Candidate for 0x007FF1F0 GUI::GUIPaperdoll::GetNoseHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF1F0
float GUI::GUIPaperdoll::GetNoseHeight()
{
    return SliderValueFromWeight(0x18, unk258, false, true);
}
