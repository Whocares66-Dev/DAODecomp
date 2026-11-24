class CCModule {
public:
    char pad0[0x498];
    void* field_0x498;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

#include "Stub.h"

class GameMode {
public:
    void OnPausedChanged(bool paused);
};

// FUNCTION: 0x006946E0
void GameMode::OnPausedChanged(bool paused)
{
    if (!paused) {
        CCModule* m = g_clientExoApp->GetModule();
        if (m != 0) {
            if (g_clientExoApp->GetModule()->field_0x498 != 0) {
                ((Stub*)g_clientExoApp->GetModule()->field_0x498)->ClearByte_0x84();
            }
        }
    }
}
