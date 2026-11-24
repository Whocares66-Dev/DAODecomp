#include "CRules.h"  // verified class header (tools/adopt.py)
class SoundManager {
public:
    static SoundManager* Get();
    void PlayOneShot(void* a, int b, bool c, int d);
};



extern CRules* g_rules;

#include <CCPlaceable.h>

// FUNCTION: 0x0074C2B0
void CCPlaceable::PlayOpenContainerSound()
{
    unsigned short a = appearance;
    ECBase::ECString s;
    if (g_rules->GetString(0x5d, a, 0x98094859, &s)) {
        SoundManager::Get()->PlayOneShot(&s, 0, false, 0);
    }
}
