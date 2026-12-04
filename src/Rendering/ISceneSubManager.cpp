#include "Graphics/ISceneSubManager.h"
#include "Animation/AnimSceneManagerDefault.h"
#include "Graphics/ISceneInstance.h"
#include "Renderer/LightManagerDefault.h"
#include "Renderer/EmitterManager.h"

// ISceneInstance uses recovered containers alongside the VC8 STL.
namespace SceneContainers
{
using std::pair;
}

// From src/Rendering/0x0046C4F0_Graphics_ISceneSubManager_ISceneSubManager.cpp
// FUNCTION: 0x0046C4F0
Graphics::ISceneSubManager::ISceneSubManager(int type, void *scene)
{
    ISceneSubManager_data.kind = type;
    ISceneSubManager_data.scene = (ISceneInstance *)scene;
}

// From src/Rendering/0x0046C510_Graphics_ISceneSubManager_ISceneSubManager.cpp
// FUNCTION: 0x0046C510
Graphics::ISceneSubManager::~ISceneSubManager()
{
}

// From src/Rendering/0x0046C620_Graphics_ISceneSubManager_Create.cpp
// FUNCTION: 0x0046C620
Graphics::ISceneSubManager *Graphics::ISceneSubManager::Create(int kind, void *scene)
{
    switch (kind)
    {
    case 0:
        return new Animation::AnimSceneManagerDefault(scene);
    case 1:
        return new Renderer::LightManagerDefault(scene);
    case 2:
        return new Renderer::EmitterManager(scene);
    }
    return 0;
}

// From src/Rendering/0x00810D30_Graphics_ISceneSubManager_OnObjectEvent.cpp
// FUNCTION: 0x00810D30
void Graphics::ISceneSubManager::OnObjectEvent(void *object, int kind)
{
    switch (kind)
    {
    case 1:
        RemoveObject(object);
        break;
    case 2:
        AddObject(object);
        break;
    }
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void Graphics::ISceneSubManager::BeginUpdate(void *, void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Graphics::ISceneSubManager::vf18(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Graphics::ISceneSubManager::PrepareFrame()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Graphics::ISceneSubManager::WaitForUpdate()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void Graphics::ISceneSubManager::vf08()
{
}
