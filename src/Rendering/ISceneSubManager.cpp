#include "../../include/Graphics/ISceneSubManager.h"
// The animation header carries its own base declaration; isolate that declaration
// while retaining the consolidated Graphics base and its layout.
#define Graphics AnimationHeaderGraphics
#include "Animation/AnimSceneManagerDefault.h"
#undef Graphics

namespace Graphics {
class ISceneInstance;
}

namespace Renderer {
class LightManagerDefault {
public:
    LightManagerDefault(void* scene);
    char pad0[0x130];
};
}

namespace Renderer {
class EmitterManager {
public:
    EmitterManager(void* owner);
    char pad0[0x64];
};
}

// From src/Rendering/0x0046C4F0_Graphics_ISceneSubManager_ISceneSubManager.cpp
// FUNCTION: 0x0046C4F0
Graphics::ISceneSubManager::ISceneSubManager(int type, void* scene)
{
    ISceneSubManager_data.kind = type;
    ISceneSubManager_data.scene = (ISceneInstance*)scene;
}

// From src/Rendering/0x0046C510_Graphics_ISceneSubManager_ISceneSubManager.cpp
// FUNCTION: 0x0046C510
Graphics::ISceneSubManager::~ISceneSubManager() {}

// From src/Rendering/0x0046C620_Graphics_ISceneSubManager_Create.cpp
// FUNCTION: 0x0046C620
Graphics::ISceneSubManager* Graphics::ISceneSubManager::Create(int kind, void* scene)
{
    switch (kind) {
    case 0:
        return (ISceneSubManager*)new Animation::AnimSceneManagerDefault(scene);
    case 1:
        return (ISceneSubManager*)new Renderer::LightManagerDefault(scene);
    case 2:
        return (ISceneSubManager*)new Renderer::EmitterManager(scene);
    }
    return 0;
}

// From src/Rendering/0x00810D30_Graphics_ISceneSubManager_OnObjectEvent.cpp
// FUNCTION: 0x00810D30
void Graphics::ISceneSubManager::OnObjectEvent(void* object, int kind)
{
    switch (kind) {
    case 1:
        OnObjectRemoved(object);
        break;
    case 2:
        OnObjectAdded(object);
        break;
    }
}
