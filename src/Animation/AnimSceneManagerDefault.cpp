#include "Multithreading/ThreadManager.h"
#include "Core/Vector.h"
#define DAO_ANIM_SCENE_BASE_DTOR_NOTHROW
#include "Animation/AnimSceneManagerDefault.h"
#undef DAO_ANIM_SCENE_BASE_DTOR_NOTHROW

class SceneObjectStub
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void *vf4C();
};

class IdHolderStub
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual unsigned int vf08();
};

// From
// src/Animation/0x0046C520_Animation_AnimSceneManagerDefault_AnimSceneManagerDefault.cpp
// FUNCTION: 0x0046C520
Animation::AnimSceneManagerDefault::AnimSceneManagerDefault(void *param_1) : Graphics::ISceneSubManager(0, param_1)
{
}

// From
// src/Animation/0x0046C580_Animation_AnimSceneManagerDefault_AnimSceneManagerDefault.cpp
// FUNCTION: 0x0046C580
Animation::AnimSceneManagerDefault::~AnimSceneManagerDefault()
{
}

// From
// src/Animation/0x00810D60_Animation_AnimSceneManagerDefault_BeginUpdate.cpp
// FUNCTION: 0x00810D60
void Animation::AnimSceneManagerDefault::BeginUpdate(void *unused1, void *unused2)
{
    Multithreading::TaskGroup *g = &taskGroup;
    g->Begin();
    unsigned int count = g->GetStageCount();
    if (count > 0)
    {
        g->removedFromQueue = false;
        g->queueRemovalAcknowledged = false;
        Multithreading::ThreadManager *tm = (Multithreading::ThreadManager *)Multithreading::ThreadManager::Get();
        tm->QueueTask(g, 0);
    }
}

// From
// src/Animation/0x00810DA0_Animation_AnimSceneManagerDefault_WaitUpdate.cpp
// FUNCTION: 0x00810DA0
void Animation::AnimSceneManagerDefault::WaitForUpdate()
{
    taskGroup.Wait();
}

// From
// src/Animation/0x00810DB0_Animation_AnimSceneManagerDefault_OnObjectAdded.cpp
// FUNCTION: 0x00810DB0
void Animation::AnimSceneManagerDefault::AddObject(void *object)
{
    void *piVar2 = ((void *(__thiscall *)(void *))(*(int *)(*(int *)object + 0x4c)))(object);
    if (piVar2 != 0)
    {
        unsigned int flags = ((unsigned int(__thiscall *)(void *))(*(int *)(*(int *)object + 0xa4)))(object);
        if ((flags & 0x40) == 0)
        {
            Multithreading::Task *task =
                ((Multithreading::Task * (__thiscall *)(void *))(*(int *)(*(int *)piVar2 + 8)))(piVar2);
            taskGroup.tasks.push_back(task);
        }
    }
}

// From
// src/Animation/0x00810E00_Animation_AnimSceneManagerDefault_OnObjectRemoved.cpp
// FUNCTION: 0x00810E00
void Animation::AnimSceneManagerDefault::RemoveObject(void *object)
{
    SceneObjectStub *obj = (SceneObjectStub *)object;
    IdHolderStub *id = (IdHolderStub *)obj->vf4C();
    if (id != 0)
    {
        unsigned int value = id->vf08();
        Core::Vector *vec = reinterpret_cast<Core::Vector *>(&taskGroup.tasks);
        vec->VectorRemoveValueUnordered(value);
    }
}

// the exe folds this body with Graphics::ISceneSubManager::OnObjectEvent (0x00810D30)
void Animation::AnimSceneManagerDefault::OnObjectEvent(void *object, int kind)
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
