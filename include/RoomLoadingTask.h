#pragma once

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(int arg1) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int taskPad[5];
};
}

class CRoom;

class RoomLoadingTask : public Multithreading::Task {
public:
    virtual int Execute(int arg1);  // override slot 2, matched, 0x005D2D30
    RoomLoadingTask(CRoom* room);
    CRoom* roomField;
};
