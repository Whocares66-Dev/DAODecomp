// Candidate for 0x007FF090 GUI::GUIPaperdoll::GetCheekShallowFull. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF090
float GUI::GUIPaperdoll::GetCheekShallowFull()
{
    return SliderValueFromWeight(0xd, unk22C, true, true);
}
