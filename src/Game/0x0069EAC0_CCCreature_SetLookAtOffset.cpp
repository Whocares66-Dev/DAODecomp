// Candidate for 0x0069EAC0 CCCreature::SetLookAtOffset.

class LookAt {
public:
    void SetNeutralOffset(float yaw, float pitch);
};

#include "CCCreature.h"


// FUNCTION: 0x0069EAC0
void CCCreature::SetLookAtOffset(float yaw, float pitch)
{
    GetLookAt()->SetNeutralOffset(yaw, pitch);
}
