#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x005277B0
void Eclipse::IGraphicsInternal::SetCurrentScene(Graphics::ISceneInstance* scene)
{
    scene58 = scene;
    ApplyLightQuality();
}
