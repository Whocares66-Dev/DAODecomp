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
void EclipseGFxExternalInterface::Callback(int a, int b, int c, int d)
{
    if (a != 0 && g_scaleformManager != 0) {
        g_scaleformManager->DispatchExternalInterface(a, b, c, d);
    }
}

EclipseGFxExternalInterface* CreateEclipseGFxExternalInterface() { return new EclipseGFxExternalInterface; }
GFxState* CreateGFxState() { return new GFxState; }
