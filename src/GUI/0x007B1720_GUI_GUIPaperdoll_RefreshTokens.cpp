// Candidate for 0x007B1720 GUI::GUIPaperdoll::RefreshTokens. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
struct TokenStringObserver {
    void Refresh();  // 0x005C7CE0
};
}

namespace GUI {
}
#define DAOH_HAS_SmartData_TokenStringObserver
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// FUNCTION: 0x007B1720
void GUI::GUIPaperdoll::RefreshTokens()
{
    tokenObserver.Refresh();
}
