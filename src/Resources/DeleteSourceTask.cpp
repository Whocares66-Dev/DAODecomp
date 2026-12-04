#include "ECResMan/DeleteSourceTask.h"

// From src/Resources/0x00A67AD0_ECResMan_DeleteSourceTask_Execute.cpp
// FUNCTION: 0x00A67AD0
int ECResMan::DeleteSourceTask::Execute(float unused)
{
    if (unk18 != 0)
    {
        delete static_cast<Multithreading::Task *>(unk18);
    }
    delete this;
    return 3;
}
