#include "../../include/ECResMan/DeleteSourceTask.h"

// From src/Resources/0x004C5430_ECResMan_DeleteSourceTask_DeleteSourceTask.cpp
// FUNCTION: 0x004C5430
ECResMan::DeleteSourceTask::DeleteSourceTask(void* source) : Multithreading::Task(7)
{
    unk18 = source;
}

// From src/Resources/0x00A67AD0_ECResMan_DeleteSourceTask_Execute.cpp
// FUNCTION: 0x00A67AD0
int ECResMan::DeleteSourceTask::Execute(float unused)
{
    if (unk18 != 0) {
        delete static_cast<Multithreading::Task*>(unk18);
    }
    delete this;
    return 3;
}
