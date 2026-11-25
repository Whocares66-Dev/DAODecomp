// Candidate for 0x0069E9D0 CCCreature::GetLookAt.

class CCCreature;

class LookAt {
public:
    LookAt(CCCreature* creature);
    int pad0[0x170 / 4];
};

#include "CCCreature.h"


// FUNCTION: 0x0069E9D0
LookAt* CCCreature::GetLookAt()
{
    if (lookAt == 0)
    {
        lookAt = new LookAt(this);
    }
    return lookAt;
}
