// Candidate for 0x007FF1B0 GUI::GUIPaperdoll::GetBridgeDepth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF1B0
float GUI::GUIPaperdoll::GetBridgeDepth()
{
    return SliderValueFromWeight(0x16, bridgeWeight, false, true);
}
