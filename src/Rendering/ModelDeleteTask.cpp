#include "../../include/ModelDeleteTask.h"

// Keep the complete Task base for both ModelDeleteTask and QueueTask's arguments.
// Restore its name at the first declaration after the manager's partial Task.
#pragma push_macro("Task")
#define Task ThreadManagerHeaderTask
#pragma push_macro("TaskPriorityMap")
#define TaskPriorityMap TaskPriorityMap; __pragma(pop_macro("Task")) __pragma(pop_macro("TaskPriorityMap")) class TaskPriorityMap
#include "Multithreading/ThreadManager.h"  // verified class header (tools/adopt.py)
#undef TaskPriorityMap

namespace Multithreading {
unsigned int GetCurrentThreadId();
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
            reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->QueueTask(task, 0);
            return;
        }
        if (model) {
            ((ModelBase*)model)->unkVf0(1);
        }
    }
}
