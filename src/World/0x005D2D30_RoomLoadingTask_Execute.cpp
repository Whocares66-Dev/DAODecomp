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

class CRoom {
public:
    void QueueObjectTasks();
    char pad0[0x371];
    unsigned char flag371;
};

class RoomLoadingTask : public Multithreading::Task {
public:
    RoomLoadingTask(void* room);
    virtual int Execute(int arg1);
    CRoom* roomField;
};

// FUNCTION: 0x005D2D30
int RoomLoadingTask::Execute(int arg1)
{
    this->roomField->QueueObjectTasks();
    this->roomField->flag371 = 0;
    typedef void (__thiscall *DelFn)(void*, int);
    DelFn del = (DelFn)(*(void***)this)[0];
    del(this, 1);
    return 3;
}
