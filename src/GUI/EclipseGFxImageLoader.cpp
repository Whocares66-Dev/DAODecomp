#include "../../include/EclipseGFxImageLoader.h"

namespace GUI {
class ScaleformManager {
public:
    void LoadImage(int arg);
};
}

extern GUI::ScaleformManager* g_scaleformManager;

// From src/GUI/0x00517390_EclipseGFxImageLoader_LoadImage.cpp
// FUNCTION: 0x00517390
void EclipseGFxImageLoader::LoadImage(int arg)
{
    g_scaleformManager->LoadImage(arg);
}

EclipseGFxImageLoader g_eclipseGFxImageLoader;
