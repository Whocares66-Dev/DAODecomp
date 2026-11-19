#include <windows.h>

namespace EC { class ChunkManager { public: void ResetAtmosphere(); }; }

class ScriptBackend {
public:
    void* GetControlledArea();
};

class CClientExoApp {
public:
    ScriptBackend* GetParty();
};

class ScriptCommand {
public:
    int RESETATMOSPHERE(int, int);
};

extern CClientExoApp* g_clientExoApp;

struct ControlledArea {
    char pad0[0x658];
    EC::ChunkManager* chunks;
};

// FUNCTION: 0x00664E80
int ScriptCommand::RESETATMOSPHERE(int, int)
{
    ScriptBackend* party = g_clientExoApp->GetParty();
    ControlledArea* area = (ControlledArea*)party->GetControlledArea();
    if (area != 0) {
        area->chunks->ResetAtmosphere();
    }
    return 0;
}
