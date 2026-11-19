// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4). Only remaining issue is an aux vtable row: ??_7RoomLoadingTask slot +0x4 is Multithreading::Task's scalar deleting destructor (0x00A67BC0), which RoomLoadingTask inherits; my candidate names it RoomLoadingTask::scalar deleting destructor (implicit). No truthful declaration of the inherited dtor name found; the address library's name is Multithreading::Task::`scalar deleting destructor'. Candidate: Task has ctor Task(int), virtual ~Task(), RunInline, Execute(float)=0, RemoveFromQueue, GetStageCount, int taskPad[5]; RoomLoadingTask stores room at +0x18 in ctor body after base ctor call. Also 0x0079B310 GetStageCount shows as Stub::ReturnOne (unnamed in library sense).
namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int taskPad[5];
};
}

class RoomLoadingTask : public Multithreading::Task {
public:
    RoomLoadingTask(void* room);
    virtual int Execute(float unused);
    void* roomField;
};

// FUNCTION: 0x005D2130
RoomLoadingTask::RoomLoadingTask(void* room) : Multithreading::Task(1) {
    this->roomField = room;
}
