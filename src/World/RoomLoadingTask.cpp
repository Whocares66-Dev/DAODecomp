#include "../../include/RoomLoadingTask.h"

class CRoom {
public:
    void QueueObjectTasks();
    char pad0[0x371];
    unsigned char flag371;
};

// From src/World/0x005D2130_RoomLoadingTask_RoomLoadingTask.cpp
// FUNCTION: 0x005D2130
RoomLoadingTask::RoomLoadingTask(CRoom* room) : Multithreading::Task(1) {
    this->roomField = room;
}

// From src/World/0x005D2D30_RoomLoadingTask_Execute.cpp
// FUNCTION: 0x005D2D30
int RoomLoadingTask::Execute(float arg1)
{
    this->roomField->QueueObjectTasks();
    this->roomField->flag371 = 0;
    typedef void (__thiscall *DelFn)(void*, int);
    DelFn del = (DelFn)(*(void***)this)[0];
    del(this, 1);
    return 3;
}
