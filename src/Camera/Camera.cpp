#include <Camera.h>
#include "CCModule.h"
#include "CClientExoApp.h"

class CArea
{
  public:
    char pad0[0x658];
    void *chunkManager;
};

// From src/Camera/0x0076F720_Camera_GetCurrentAreaChunkManager.cpp
// FUNCTION: 0x0076F720
void *Camera::GetCurrentAreaChunkManager()
{
    void *result = 0;
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        CArea *area = (CArea *)(module->CurrentArea());
        if (area != 0)
        {
            result = area->chunkManager;
        }
    }
    return result;
}
