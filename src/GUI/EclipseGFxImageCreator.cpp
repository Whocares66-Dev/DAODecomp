#include "EclipseGFxImageCreator.h"

namespace GUI
{
class ScaleformManager
{
  public:
    void *CreateAtlasImage(ImageCreateInfo &createInfo);
};
} // namespace GUI

extern GUI::ScaleformManager *g_scaleformManager;

// From src/GUI/0x00512310_EclipseGFxImageCreator_CreateImage.cpp
// FUNCTION: 0x00512310
void *EclipseGFxImageCreator::CreateImage(GUI::ImageCreateInfo &createInfo)
{
    switch (createInfo.type)
    {
    case 2:
        return g_scaleformManager->CreateAtlasImage(createInfo);
    default:
        return GFxImageCreator::CreateImage(createInfo);
    }
}

EclipseGFxImageCreator *CreateEclipseGFxImageCreator()
{
    return new EclipseGFxImageCreator;
}
