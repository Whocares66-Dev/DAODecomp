class PortraitRenderer {
public:
    ~PortraitRenderer();
};

#include "CCCreature.h"


// FUNCTION: 0x0069F470
bool CCCreature::ReleasePortrait()
{
    if (portraitRenderer != 0)
    {
        delete portraitRenderer;
        portraitRenderer = 0;
    }
    return true;
}
