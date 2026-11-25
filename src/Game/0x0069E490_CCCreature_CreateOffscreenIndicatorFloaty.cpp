// Candidate for 0x0069E490 CCCreature::CreateOffscreenIndicatorFloaty.

class CCCreature;

namespace GUI {
class GUIFloatyLayer {
public:
    unsigned int AddFloaty(::CCCreature* owner, int kind);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

#include "CCCreature.h"


// FUNCTION: 0x0069E490
void CCCreature::CreateOffscreenIndicatorFloaty()
{
    if (offscreenIndicatorFloaty == 0)
    {
        offscreenIndicatorFloaty = FloatyLayer::Get()->AddFloaty(this, 5);
    }
}
