// Candidate for 0x007BBFF0 GUI::GUIPaperdoll::SetMode. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007BBFF0
void GUI::GUIPaperdoll::SetMode(int mode)
{
    unk140 = mode;
    Setup();
}
