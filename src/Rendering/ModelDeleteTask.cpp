#include "ModelDeleteTask.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Multithreading/ThreadManager.h"

namespace Multithreading
{
unsigned int GetCurrentThreadId();
}

#include "Animation/KeyedEntryList.h"

extern unsigned int __security_cookie;

extern unsigned int g_graphicsThreadId;

// From src/Rendering/0x00A67B00_ModelDeleteTask_Queue.cpp
// FUNCTION: 0x00A67B00
void AnimModelLods::Queue(Graphics::IBaseObject *model)
{
    if (!KeyedEntryList::ReleaseIfListed(model))
    {
        if ((int)Multithreading::GetCurrentThreadId() != g_graphicsThreadId)
        {
            Multithreading::Task *task = new ModelDeleteTask(model);
            reinterpret_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->QueueTask(task, 0);
            return;
        }
        delete model;
    }
}

// folded in the exe with ECResMan::DeleteSourceTask::Execute (0x00A67AD0)
int ModelDeleteTask::Execute(float)
{
    if (model != 0)
    {
        delete static_cast<Multithreading::Task *>(model);
    }
    delete this;
    return 3;
}
