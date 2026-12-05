// The original translation unit of the object 0x0052BD90..0x0052BE40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AppPCH.h"
#include "Eclipse/PlatformWin32.h"
#include <string.h>
#include "CClientOptions.h"
#include "CpuFeatures.h"
#include "ECFileAccess/Aliases.h"
#include "ECInput/Event.h"
#include "ECInput/RawInputWin32.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Eclipse/SplashScreen.h"
#include "Graphics.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/ISceneInstance.h"
#include "Input/DeviceStates.h"
#include "Multithreading/ThreadManager.h"
#include "Physics/PhysicsManager.h"
#include "Renderer/EclipseUmbraScene.h"
#include "dao_vc8_intrin.h"
#include "Console/Console.h"
#include "InputModes.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CommitOptionsMessage.h"
#include "MessageRegistry.h"

extern CClientOptions *g_ClientOptions;

extern Eclipse::IGraphicsInternal *g_graphics;

extern Eclipse::IPlatform *g_platform;

extern Eclipse::SplashScreen g_splashScreen;

namespace Eclipse
{
extern HWND g_splashOwner;

extern int *g_splashPixels;

extern int *g_splashDibBits;

extern HDC g_splashWindowDC;

extern HDC g_splashMemoryDC;

extern HBITMAP g_splashDibSection;

extern int g_splashWidth;

extern int g_splashHeight;

extern int g_splashWindowX;

extern int g_splashWindowY;

} // namespace Eclipse

static __forceinline Renderer::EclipseUmbraScene *GetUmbraScene(Graphics::ISceneInstance *scene)
{
    return scene->umbraScene;
}

namespace Eclipse
{
// FUNCTION: 0x0052BD90
void *__cdecl CreateGraphics()
{
    g_graphics = new IGraphicsInternal();
    return g_graphics;
}

// FUNCTION: 0x0052BE10
void __cdecl DestroyGraphics()
{
    if (g_graphics)
    {
        delete g_graphics;
        g_graphics = 0;
    }
}

} // namespace Eclipse
