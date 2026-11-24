#include "Multithreading/ThreadManager.h"
#include "Multithreading/TaskGroup.h"

// FUNCTION: 0x004D7D60
void Multithreading::TaskGroup::Begin()
{
    if (!ThreadManager::Get()->IsShuttingDown()) {
        unk1C.Exchange(tasks.size() - 1);
        unk20.Exchange(tasks.size());
    }
}
