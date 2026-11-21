#include "../../include/EclipseGFxFSCommandHandler.h"

namespace GUI {
class ScaleformManager {
public:
    void DispatchFSCommand(int* a, int b, int c);
};
}

extern GUI::ScaleformManager* g_scaleformManager;

// From src/GUI/0x00511030_EclipseGFxFSCommandHandler_Callback.cpp
// FUNCTION: 0x00511030
void EclipseGFxFSCommandHandler::Callback(int* a, int b, int c)
{
    if (a != 0 && g_scaleformManager != 0) {
        g_scaleformManager->DispatchFSCommand(a, b, c);
    }
}

EclipseGFxFSCommandHandler* MakeEclipseGFxFSCommandHandler() { return new EclipseGFxFSCommandHandler; }

