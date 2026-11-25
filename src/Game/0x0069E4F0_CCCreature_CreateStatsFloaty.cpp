// Candidate for 0x0069E4F0 CCCreature::CreateStatsFloaty.

namespace GUI {
class GUIFloatyLayer {
public:
    unsigned int AddFloaty(void* owner, int kind);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

#include "CCCreature.h"


// FUNCTION: 0x0069E4F0
void CCCreature::CreateStatsFloaty()
{
    if (statsFloaty == 0) {
        statsFloaty = FloatyLayer::Get()->AddFloaty(this, 1);
    }
}
