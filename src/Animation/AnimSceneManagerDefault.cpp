#include "Multithreading/ThreadManager.h"
#include "Core/Vector.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "Animation/AnimationTask.h"
#define DAO_ANIM_SCENE_BASE_DTOR_NOTHROW
#include "Animation/AnimSceneManagerDefault.h"
#undef DAO_ANIM_SCENE_BASE_DTOR_NOTHROW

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
    Graphics::IBaseObject *obj = static_cast<Graphics::IBaseObject *>(object);
    Graphics::IAnimatable *anim = obj->AsAnimatable();
    if (anim != 0)
    {
        unsigned int flags = obj->GetFlags();
        if ((flags & 0x40) == 0)
        {
            Multithreading::Task *task = anim->GetAnimationTask();
            taskGroup.tasks.push_back(task);
        }
    }
}

// From
// src/Animation/0x00810E00_Animation_AnimSceneManagerDefault_OnObjectRemoved.cpp
// FUNCTION: 0x00810E00
void Animation::AnimSceneManagerDefault::RemoveObject(void *object)
{
    Graphics::IBaseObject *obj = (Graphics::IBaseObject *)object;
    Graphics::IAnimatable *id = obj->AsAnimatable();
    if (id != 0)
    {
        unsigned int value = (unsigned int)id->GetAnimationTask();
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
