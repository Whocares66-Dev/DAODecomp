#include "Multithreading/TaskGroup.h"
#include "Multithreading/ThreadManager.h"

extern Multithreading::ThreadManager* g_threadManager;

// FUNCTION: 0x004D7DC0
Multithreading::TaskGroup::~TaskGroup()
{
    if (g_threadManager != 0)
        ThreadManager::Get()->RemoveTask(this);
}
