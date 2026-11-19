// Candidate for 0x007FF2B0 GUI::GUIPaperdoll::GetEarHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF2B0
float GUI::GUIPaperdoll::GetEarHeight()
{
    return SliderValueFromWeight(0x1f, unk274, false, true);
}
