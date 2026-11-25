// Candidate for 0x0076F720 Camera::GetCurrentAreaChunkManager.

#include "CCModule.h"
#include "Camera.h"
class CArea {
public:
    char pad0[0x658];
    void* chunkManager;
};


#include "CClientExoApp.h"




// FUNCTION: 0x0076F720
void* Camera::GetCurrentAreaChunkManager()
{
    void* result = 0;
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        CArea* area = (CArea *)(module->CurrentArea());
        if (area != 0) {
            result = area->chunkManager;
        }
    }
    return result;
}
