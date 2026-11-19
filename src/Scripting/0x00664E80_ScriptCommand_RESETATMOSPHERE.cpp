#include <windows.h>

namespace EC { class ChunkManager { public: void ResetAtmosphere(); }; }

class CCArea {
public:
    char pad0[0x658];
    EC::ChunkManager* chunks;
};

class CCParty {
public:
    CCArea* GetControlledArea();
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

class ScriptCommand {
public:
    int RESETATMOSPHERE(int, int);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00664E80
int ScriptCommand::RESETATMOSPHERE(int, int)
{
    CCParty* party = g_clientExoApp->GetParty();
    CCArea* area = party->GetControlledArea();
    if (area != 0) {
        area->chunks->ResetAtmosphere();
    }
    return 0;
}
