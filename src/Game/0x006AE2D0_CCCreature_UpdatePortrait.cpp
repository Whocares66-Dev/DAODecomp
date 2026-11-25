// Candidate for 0x006AE2D0 CCCreature::UpdatePortrait.

class PortraitRenderer {
public:
    char pad0[0xd70];
    PortraitRenderer(void* owner);
    void Render(int a, int b, int c);
};

#include "CCCreature.h"


// FUNCTION: 0x006AE2D0
bool CCCreature::UpdatePortrait()
{
    if (portraitRenderer == 0)
    {
        portraitRenderer = new PortraitRenderer(this);
    }
    ApplySavedPortraitSettings();
    portraitRenderer->Render(1, 1, 1);
    return true;
}
