#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#include "Renderer/LightManagerDefault.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
// FUNCTION: 0x005272F0
void Eclipse::IGraphicsInternal::ApplySceneLightQuality(Graphics::ISceneInstance* scene)
{
    void* manager = scene->GetManager(1);
    if (manager != 0)
        ((Renderer::LightManagerDefault*)manager)->ApplyQuality();
}
