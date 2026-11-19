// Candidate for 0x007FF970 GUI::GUIPaperdoll::GetTattooCount.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007FF970
int GUI::GUIPaperdoll::GetTattooCount()
{
    int begin = tattooBegin;
    if (begin == 0) {
        return 0;
    }
    return (tattooEnd - begin) >> 5;
}
