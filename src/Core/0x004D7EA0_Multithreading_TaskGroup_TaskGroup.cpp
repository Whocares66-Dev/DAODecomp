#include "Multithreading/TaskGroup.h"

// FUNCTION: 0x004D7EA0
Multithreading::TaskGroup::TaskGroup()
    : Task(0), unk20(0), tasks(0)
{
    unk1C.Exchange(-1);
    unk19 = true;
    unk18 = true;
}
