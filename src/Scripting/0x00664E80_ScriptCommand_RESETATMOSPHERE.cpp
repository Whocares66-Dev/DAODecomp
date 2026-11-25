#include "ScriptCommand.h"
#include <windows.h>

namespace EC { class ChunkManager { public: void ResetAtmosphere(); }; }

#include "CCArea.h"


class CCParty {
public:
    CCArea* GetControlledArea();
};

class CClientExoApp {
public:
    CCParty* GetParty();
};



extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x00664E80
int ScriptCommand::RESETATMOSPHERE(int, int)
{
    CCParty* party = g_clientExoApp->GetParty();
    CCArea* area = party->GetControlledArea();
    if (area != 0) {
        area->chunkManager_658->ResetAtmosphere();
    }
    return 0;
}
