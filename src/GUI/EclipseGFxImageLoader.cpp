#include "EclipseGFxImageLoader.h"

namespace GUI
{
class ScaleformManager
{
  public:
    GImageInfoBase *LoadImage(const char *purl);
};
} // namespace GUI

extern GUI::ScaleformManager *g_scaleformManager;

// From src/GUI/0x00517390_EclipseGFxImageLoader_LoadImage.cpp
// FUNCTION: 0x00517390
GImageInfoBase *EclipseGFxImageLoader::LoadImage(const char *purl)
{
    return g_scaleformManager->LoadImage(purl);
}

EclipseGFxImageLoader g_eclipseGFxImageLoader;
