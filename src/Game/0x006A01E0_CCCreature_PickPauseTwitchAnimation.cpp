// Candidate for 0x006A01E0 CCCreature::PickPauseTwitchAnimation.

#include <stdlib.h>

class CClientExoApp {
public:
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x006A01E0
int __cdecl PickPauseTwitchAnimation(void)
{
    int result = 0;
    int mode = g_clientExoApp->GetGameMode();
    if (mode >= 0 && (mode <= 1 || mode == 3))
    {
        result = rand() % 5 + 0x280;
    }
    return result;
}
