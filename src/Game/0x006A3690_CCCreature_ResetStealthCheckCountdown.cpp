// Candidate for 0x006A3690 CCCreature::ResetStealthCheckCountdown.

#include "CRules.h"  // verified class header (tools/adopt.py)
class CCParty {
public:
    int IsInParty(unsigned int id);
};

#include "Stub.h"



#include "CCCreature.h"


// FUNCTION: 0x006A3690
void CCCreature::ResetStealthCheckCountdown(int otherId, bool force)
{
    if (force || stealthCheckCountdown <= 0)
    {
        CCParty* party = GetParty();
        int b = reinterpret_cast<Stub*>(&isInParty)->GetByte_0xC();
        int in = party->IsInParty(otherId);
        if (b != 0)
        {
            if (in == 0)
            {
            }
            else
            {
                return;
            }
        }
        else
        {
            if (in == 0)
            {
                return;
            }
        }
        float v = CRules::GetGlobalFloat(0xb, 0x3fc13de1, 0.0f);
        stealthCheckCountdown = (int)v;
    }
}
