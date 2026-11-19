// Candidate for 0x007FEFD0 GUI::GUIPaperdoll::GetOverbiteUnderbite. Check: python tools/daocheck.py <this file>

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FEFD0
float GUI::GUIPaperdoll::GetOverbiteUnderbite()
{
    return SliderValueFromWeight(3, unk204, false, true);
}
