// Candidate for 0x007FEF70 GUI::GUIPaperdoll::GetMouthHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FEF70
float GUI::GUIPaperdoll::GetMouthHeight()
{
    return SliderValueFromWeight(0, unk1F8, false, true);
}
