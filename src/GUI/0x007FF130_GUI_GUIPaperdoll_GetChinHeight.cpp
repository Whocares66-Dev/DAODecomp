// Candidate for 0x007FF130 GUI::GUIPaperdoll::GetChinHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF130
float GUI::GUIPaperdoll::GetChinHeight()
{
    return SliderValueFromWeight(0x12, unk240, false, true);
}
