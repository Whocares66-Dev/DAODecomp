#include "PCH/AnimationPCH.h"
#include "Multithreading/ThreadManager.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IBaseObject.h"
#include "Animation/AnimationTask.h"
#include "Animation/AnimSceneManagerDefault.h"

// FUNCTION: 0x00810D30
void Animation::AnimSceneManagerDefault::OnObjectEvent(Graphics::IBaseObject *object, int kind)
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

// FUNCTION: 0x00810D60
void Animation::AnimSceneManagerDefault::BeginUpdate(Graphics::ISceneInstance *, Renderer::ICameraInternal *)
{
    Multithreading::TaskGroup *g = &taskGroup;
    g->Begin();
    unsigned int count = g->GetStageCount();
    if (count > 0)
    {
        g->removedFromQueue = false;
        g->queueRemovalAcknowledged = false;
        Multithreading::ThreadManager *tm = Multithreading::ThreadManager::Get();
        tm->QueueTask(g, 0);
    }
}

// FUNCTION: 0x00810DA0
void Animation::AnimSceneManagerDefault::WaitForUpdate()
{
    taskGroup.Wait();
}

// FUNCTION: 0x00810DB0
void Animation::AnimSceneManagerDefault::AddObject(Graphics::IBaseObject *object)
{
    Graphics::IAnimatable *anim = object->AsAnimatable();
    if (anim != 0)
    {
        unsigned int flags = object->GetFlags();
        if ((flags & 0x40) == 0)
        {
            taskGroup.tasks.push_back(anim->GetAnimationTask());
        }
    }
}

// FUNCTION: 0x00810E00
void Animation::AnimSceneManagerDefault::RemoveObject(Graphics::IBaseObject *object)
{
    Graphics::IAnimatable *anim = object->AsAnimatable();
    if (anim != 0)
    {
        taskGroup.tasks.RemoveValueUnordered(anim->GetAnimationTask());
    }
}
