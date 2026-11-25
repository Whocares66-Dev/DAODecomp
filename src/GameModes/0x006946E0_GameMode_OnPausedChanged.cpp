class CCModule {
public:
    char pad0[0x498];
    void* field_0x498;
};

#include "CClientExoApp.h"



#include "Stub.h"

#include "GameMode.h"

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
