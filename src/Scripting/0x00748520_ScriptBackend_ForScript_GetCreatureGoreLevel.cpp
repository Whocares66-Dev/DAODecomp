// Candidate for 0x00748520 ScriptBackend::ForScript_GetCreatureGoreLevel. Check: python tools/daocheck.py <this file>

struct Stub {
    bool GetByte_0xC();
};

class CClientOptions {
public:
    int pad0[0x88 / 4];
    char field_0x88;
};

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
        if (!((Stub*)&g_ClientOptions->field_0x88)->GetByte_0xC()) {
            return 0.0f;
        }
    }
    return creatureGoreLevel;
}
