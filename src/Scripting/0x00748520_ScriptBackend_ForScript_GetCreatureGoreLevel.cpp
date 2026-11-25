// Candidate for 0x00748520 ScriptBackend::ForScript_GetCreatureGoreLevel. Check: python tools/daocheck.py <this file>

#include "Stub.h"

#include "CClientOptions.h"


extern CClientOptions* g_ClientOptions;

class ScriptBackend {
public:
    int pad0[0x180 / 4];
    float creatureGoreLevel;
    float ForScript_GetCreatureGoreLevel();
};

// FUNCTION: 0x00748520
float ScriptBackend::ForScript_GetCreatureGoreLevel()
{
    if (g_ClientOptions != 0) {
        if (!((Stub*)&g_ClientOptions->attr88)->GetByte_0xC()) {
            return 0.0f;
        }
    }
    return creatureGoreLevel;
}
