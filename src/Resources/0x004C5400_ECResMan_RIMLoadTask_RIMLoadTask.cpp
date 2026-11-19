namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(void* arg) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int unk4[5];
};
}

namespace ECResMan {
class RIMLoadTask : public Multithreading::Task {
public:
    RIMLoadTask(void* source, int a, int b);
    virtual int Execute(void* arg);
    void* source;
    int a;
    int b;
};
}

// FUNCTION: 0x004C5400
ECResMan::RIMLoadTask::RIMLoadTask(void* source, int a, int b)
    : Multithreading::Task(5)
{
    this->source = source;
    this->a = a;
    this->b = b;
}
