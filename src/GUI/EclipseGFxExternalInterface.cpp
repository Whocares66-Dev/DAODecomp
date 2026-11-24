#include "../../include/EclipseGFxExternalInterface.h"

namespace GUI {
class ScaleformManager {
public:
    void DispatchExternalInterface(int a, int b, int c, int d);
};
}

extern GUI::ScaleformManager* g_scaleformManager;

// From src/GUI/0x00511050_EclipseGFxExternalInterface_Callback.cpp
// FUNCTION: 0x00511050
void EclipseGFxExternalInterface::Callback(GFxMovieView* movieView, const char* methodName, const GFxValue* args, UInt argCount)
{
    if (movieView != 0 && g_scaleformManager != 0) {
        g_scaleformManager->DispatchExternalInterface((int)movieView, (int)methodName, (int)args, (int)argCount);
    }
}

EclipseGFxExternalInterface* CreateEclipseGFxExternalInterface() { return new EclipseGFxExternalInterface; }
