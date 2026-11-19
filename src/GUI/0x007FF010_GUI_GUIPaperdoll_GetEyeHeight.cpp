// Candidate for 0x007FF010 GUI::GUIPaperdoll::GetEyeHeight. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF010
float GUI::GUIPaperdoll::GetEyeHeight()
{
    return SliderValueFromWeight(5, unk20C, false, true);
}
