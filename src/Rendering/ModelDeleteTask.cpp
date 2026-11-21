#include "../../include/ModelDeleteTask.h"

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

namespace Multithreading {
class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

class KeyedEntryList {
public:
    static bool ReleaseIfListed(void* object);
};

class ModelBase {
public:
    virtual void unkVf0(int flags);
};

extern unsigned int __security_cookie;

extern int g_graphicsThreadId;

// From src/Rendering/0x00A67B00_ModelDeleteTask_Queue.cpp
// FUNCTION: 0x00A67B00
void __stdcall ModelDeleteTask::Queue(void* model)
{
    if (!KeyedEntryList::ReleaseIfListed(model)) {
        if ((int)Multithreading::GetCurrentThreadId() != g_graphicsThreadId) {
            Multithreading::Task* task = new ModelDeleteTask(model);
            Multithreading::ThreadManager::Get()->QueueTask(task, 0);
            return;
        }
        if (model) {
            ((ModelBase*)model)->unkVf0(1);
        }
    }
}
