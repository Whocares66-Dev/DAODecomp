namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    int unk4[5];
};
}

namespace ECResMan {
class ResMan {
public:
    void FinishRimLoad(void* source, int a, int b);
};

ResMan* Manager();

class RIMLoadTask : public Multithreading::Task {
public:
    RIMLoadTask(void* source, int a, int b);
    virtual int Execute(void* arg);
    void* source;
    int a;
    int b;
};
}

// FUNCTION: 0x004C8520
int ECResMan::RIMLoadTask::Execute(void* arg)
{
    ResMan* r = Manager();
    r->FinishRimLoad(this->source, this->a, this->b);
    delete this;
    return 3;
}
