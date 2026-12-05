// The original translation unit of the object 0x00511030..0x00511070 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "EclipseGFxFSCommandHandler.h"
#include "GUI/ScaleformManager.h"

extern GUI::ScaleformManager *g_scaleformManager;

#include "EclipseGFxExternalInterface.h"

// FUNCTION: 0x00511030
void EclipseGFxFSCommandHandler::Callback(GFxMovieView *pmovie, const char *pcommand, const char *parg)
{
    if (pmovie != 0 && g_scaleformManager != 0)
    {
        g_scaleformManager->DispatchFSCommand(pmovie, (char *)pcommand, (int)parg);
    }
}

EclipseGFxFSCommandHandler *MakeEclipseGFxFSCommandHandler()
{
    return new EclipseGFxFSCommandHandler;
}

// FUNCTION: 0x00511050
void EclipseGFxExternalInterface::Callback(GFxMovieView *movieView, const char *methodName, const GFxValue *args,
                                           UInt argCount)
{
    if (movieView != 0 && g_scaleformManager != 0)
    {
        g_scaleformManager->DispatchExternalInterface(movieView, (char *)methodName, (int)args, (int)argCount);
    }
}

EclipseGFxExternalInterface *CreateEclipseGFxExternalInterface()
{
    return new EclipseGFxExternalInterface;
}
