// Candidate for 0x007FF050 GUI::GUIPaperdoll::GetCheekboneDepth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF050
float GUI::GUIPaperdoll::GetCheekboneDepth()
{
    return SliderValueFromWeight(0xb, cheekboneWeight, false, true);
}
