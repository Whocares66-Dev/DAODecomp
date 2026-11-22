#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)
#include "Renderer/LightManagerDefault.h"  // verified class header (tools/adopt.py)
namespace Eclipse {
class IGraphicsInternal {
public:
    void ApplySceneLightQuality(void* scene);
};
}

// FUNCTION: 0x005272F0
void Eclipse::IGraphicsInternal::ApplySceneLightQuality(void* scene)
{
    void* manager = ((Graphics::ISceneInstance*)scene)->GetManager(1);
    if (manager != 0)
        ((Renderer::LightManagerDefault*)manager)->ApplyQuality();
}
