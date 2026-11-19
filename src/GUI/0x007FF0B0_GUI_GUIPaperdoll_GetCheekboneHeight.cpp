// Candidate for 0x007FF0B0 GUI::GUIPaperdoll::GetCheekboneHeight. Check: python tools/daocheck.py <this file>

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF0B0
float GUI::GUIPaperdoll::GetCheekboneHeight()
{
    return SliderValueFromWeight(0xe, unk230, false, true);
}
