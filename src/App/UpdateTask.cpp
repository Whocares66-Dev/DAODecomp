#include "Eclipse/UpdateTask.h"
#include "Multithreading/ThreadManager.h"

namespace Eclipse
{
class EclipseGame
{
  public:
    static EclipseGame *Get();
    bool Update();
};
} // namespace Eclipse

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
        bool updated = Eclipse::EclipseGame::Get()->Update();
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
class ISceneInstance;

class GraphicsDevice
{
  public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void SetScene(ISceneInstance *scene);
};

extern GraphicsDevice *g_graphics;

#include "Stub.h"

class GuiObject
{
  public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void *GetScene();
};

// FUNCTION: 0x0040AFE0
void EclipseGame::CreateScenes()
{
    ISceneInstance *s = (ISceneInstance *)(CreateScene(true, true));
    mainScene = (Graphics::ISceneInstance *)(s);
    ((Stub *)s)->NoOp_4(L"MainScene");
    void *g = ((Stub *)mainScene)->GetDword_0xC0();
    guiScene = ((GuiObject *)g)->GetScene();
    ((Stub *)guiScene)->NoOp_4(L"GUIScene");
    g_graphics->SetScene((ISceneInstance *)(mainScene));
}
