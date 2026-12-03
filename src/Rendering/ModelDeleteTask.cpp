#include "ModelDeleteTask.h"

#include "Multithreading/ThreadManager.h"

namespace Multithreading
{
unsigned int GetCurrentThreadId();
}

#include "Animation/KeyedEntryList.h"

class ModelBase
{
  public:
    virtual void unkVf0(int flags);
};

extern unsigned int __security_cookie;

extern unsigned int g_graphicsThreadId;

// From src/Rendering/0x00A67B00_ModelDeleteTask_Queue.cpp
// FUNCTION: 0x00A67B00
void __stdcall ModelDeleteTask::Queue(void *model)
{
    if (!KeyedEntryList::ReleaseIfListed(model))
    {
        if ((int)Multithreading::GetCurrentThreadId() != g_graphicsThreadId)
        {
            Multithreading::Task *task = new ModelDeleteTask(model);
            reinterpret_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->QueueTask(task, 0);
            return;
        }
        if (model)
        {
            ((ModelBase *)model)->unkVf0(1);
        }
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
