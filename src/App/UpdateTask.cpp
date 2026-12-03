#include "Eclipse/UpdateTask.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Multithreading/ThreadManager.h"
#include "EclipseGame.h"

// From src/App/0x00402790_Eclipse_UpdateTask_GetName.cpp
// FUNCTION: 0x00402790
const char *Eclipse::UpdateTask::GetName()
{
    return "R";
}

// From src/App/0x00413310_Eclipse_UpdateTask_Execute.cpp
// FUNCTION: 0x00413310
int Eclipse::UpdateTask::Execute(float step)
{
    if (reinterpret_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->IsShuttingDown())
    {
        return 4;
    }
    int result;
    if (this->flag18 == 1)
    {
        result = 4;
        delete this;
    }
    else
    {
        result = 2;
        bool updated = EclipseGame::Get()->Update();
        this->flag18 = updated ? 0 : 1;
    }
    return result;
}

Eclipse::UpdateTask *CreateUpdateTaskForVtable()
{
    return new Eclipse::UpdateTask;
}

// From src/App/0x0040AFE0_EclipseGame_CreateScenes.cpp
// Candidate for 0x0040AFE0 EclipseGame::CreateScenes. Check: python
// tools/daocheck.py <this file>

#include "Graphics/ISceneInstance.h"
#include "EclipseGame.h"

extern Eclipse::IGraphicsInternal *g_graphics;

// FUNCTION: 0x0040AFE0
void EclipseGame::CreateScenes()
{
    Graphics::ISceneInstance *s = CreateScene(true, true);
    mainScene = s;
    s->SetName(L"MainScene");
    Graphics::ICamera *g = static_cast<Graphics::ICamera *>(mainScene->GetCamera());
    guiScene = g->GetScene();
    static_cast<Graphics::ISceneInstance *>(guiScene)->SetName(L"GUIScene");
    g_graphics->SetCurrentScene(mainScene);
}
