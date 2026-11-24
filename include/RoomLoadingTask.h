#pragma once
#include "Multithreading/Task.h"


class CRoom;

class RoomLoadingTask : public Multithreading::Task {
public:
    virtual int Execute(float arg1);  // override slot 2, matched, 0x005D2D30
    RoomLoadingTask(CRoom* room);
    CRoom* roomField;
};
