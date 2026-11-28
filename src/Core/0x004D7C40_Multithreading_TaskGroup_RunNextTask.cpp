#include "Multithreading/TaskGroup.h"

// FUNCTION: 0x004D7C40
void Multithreading::TaskGroup::RunNextTask()
{
    int idx = nextTaskIndex.PostDecrement();
    if (idx >= 0)
    {
        Task *&t = tasks[idx];
        t->Execute(1.0f);
        outstandingTaskCount.PostDecrement();
    }
    else
    {
        nextTaskIndex.Exchange(-1);
    }
}
