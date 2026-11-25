#include "CCModule.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include "LoadVFXTask.h"
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0067C070
int CCArea::CreateVisual(int request, int a, int b, int c, int d)
{
    if (!g_clientExoApp->GetModule())
        return -1;

    ((int*)request)[1] = CGameObject_data.Get();
    return VfxManager::Get()->Place((void*)request, a, b, c, d, 0);
}
