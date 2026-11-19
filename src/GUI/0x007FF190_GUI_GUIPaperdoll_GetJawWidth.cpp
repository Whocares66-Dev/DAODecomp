// Candidate for 0x007FF190 GUI::GUIPaperdoll::GetJawWidth. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF190
float GUI::GUIPaperdoll::GetJawWidth()
{
    return SliderValueFromWeight(0x15, unk24C, false, true);
}
