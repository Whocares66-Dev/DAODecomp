#include "CCObject.h"
#include "CCCreature.h"
class LookAt {
public:
    void Disable();
    void Enable();
};

class CCBase0 {
public:
    virtual ~CCBase0();
    int pad0[(0x70 - 4) / 4];
};



// FUNCTION: 0x0069F590
void CCCreature::SetAnimationPaused(unsigned char paused)
{
    CCObject::SetAnimationPaused(paused);
    if (paused)
        GetLookAt()->Disable();
    else
        GetLookAt()->Enable();
}
