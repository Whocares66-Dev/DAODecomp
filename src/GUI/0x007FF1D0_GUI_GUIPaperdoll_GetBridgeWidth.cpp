// Candidate for 0x007FF1D0 GUI::GUIPaperdoll::GetBridgeWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF1D0
float GUI::GUIPaperdoll::GetBridgeWidth()
{
    return SliderValueFromWeight(0x17, unk254, false, true);
}
