// Candidate for 0x0069EAF0 CCCreature::UpdateLookAt.

class LookAt {
public:
    void Update(float dt);
};

#include "CCCreature.h"


// FUNCTION: 0x0069EAF0
void CCCreature::UpdateLookAt(float dt)
{
    if (lookAtEnabled)
    {
        if (GetLookAt())
        {
            GetLookAt()->Update(dt);
        }
    }
}
