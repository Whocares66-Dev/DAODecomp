// Candidate for 0x0069EA50 CCCreature::SetLookAtEnabled.

class LookAt {
public:
    void ResetToNeutral();
};

#include "CCCreature.h"


// FUNCTION: 0x0069EA50
void CCCreature::SetLookAtEnabled(bool enabled)
{
    if (lookAtEnabled)
    {
        if (!enabled)
        {
            if (GetLookAt() != 0)
            {
                LookAt* l = (LookAt*)GetLookAt();
                l->ResetToNeutral();
            }
        }
        lookAtEnabled = enabled;
        return;
    }
    lookAtEnabled = enabled;
}
