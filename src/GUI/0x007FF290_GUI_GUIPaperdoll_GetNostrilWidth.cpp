// Candidate for 0x007FF290 GUI::GUIPaperdoll::GetNostrilWidth. Check: python tools/daocheck.py <this file>

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF290
float GUI::GUIPaperdoll::GetNostrilWidth()
{
    return SliderValueFromWeight(0x1d, unk26C, false, true);
}
