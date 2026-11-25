#include "Multithreading/TaskGroup.h"


// FUNCTION: 0x004D7D40
int Multithreading::TaskGroup::Execute(float dt)
{
    RunNextTask();
    if (this->unk19 != 0) {
        this->unk18 = 1;
    }
    return 3;
}
