class PortraitRenderer {
public:
    unsigned char Render(int a, int b, int c);
};

#include "CCCreature.h"


// FUNCTION: 0x0069ED50
unsigned char CCCreature::RenderPortrait()
{
    unsigned char result = 1;
    if (portraitRenderer != 0)
        result = portraitRenderer->Render(0, 1, 1);
    return result;
}
