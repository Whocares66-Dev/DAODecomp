#include "Eclipse/IGraphicsInternal.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics {
class ISceneInstance;
}

// FUNCTION: 0x00528450
void Eclipse::IGraphicsInternal::ApplyLightQuality()
{
    unsigned i;
    if (scene58 != 0)
        ApplySceneLightQuality(scene58);
    for (i = 0; i < offscreenScenes.size(); i++) {
        Graphics::ISceneInstance*& p = offscreenScenes[i];
        if (p != 0) {
            ApplySceneLightQuality(offscreenScenes[i]);
        }
    }
}
