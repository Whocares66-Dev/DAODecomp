#include "../../include/EclipseGFxFSCommandHandler.h"

namespace GUI {
class ScaleformManager {
public:
    void DispatchFSCommand(GFxMovieView* pmovie, const char* pcommand, const char* parg);
};
}

extern GUI::ScaleformManager* g_scaleformManager;

// From src/GUI/0x00511030_EclipseGFxFSCommandHandler_Callback.cpp
// FUNCTION: 0x00511030
void EclipseGFxFSCommandHandler::Callback(GFxMovieView* pmovie, const char* pcommand, const char* parg)
{
    if (pmovie != 0 && g_scaleformManager != 0) {
        g_scaleformManager->DispatchFSCommand(pmovie, pcommand, parg);
    }
}

EclipseGFxFSCommandHandler* MakeEclipseGFxFSCommandHandler() { return new EclipseGFxFSCommandHandler; }

