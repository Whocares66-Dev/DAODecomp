#include "RoomLoadingTask.h"
#include "CRoom.h"

// From src/World/0x005D2130_RoomLoadingTask_RoomLoadingTask.cpp
// FUNCTION: 0x005D2130
RoomLoadingTask::RoomLoadingTask(CRoom *room) : Multithreading::Task(1)
{
    this->roomField = room;
}

// From src/World/0x005D2D30_RoomLoadingTask_Execute.cpp
// FUNCTION: 0x005D2D30
int RoomLoadingTask::Execute(float arg1)
{
    this->roomField->QueueObjectTasks();
    this->roomField->loadingInBackground = 0;
    typedef void(__thiscall * DelFn)(void *, int);
    DelFn del = (DelFn)(*(void ***)this)[0];
    del(this, 1);
    return 3;
}
