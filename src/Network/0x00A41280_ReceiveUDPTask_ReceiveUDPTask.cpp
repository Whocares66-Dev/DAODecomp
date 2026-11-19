namespace Multithreading {
class Task {
public:
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
};
}

class ReceiveUDPTask : public Multithreading::Task {
public:
    virtual ~ReceiveUDPTask();
    virtual int Execute(float timeBudget);
    int pad0[5];
    Multithreading::Task* unk18;
};

// FUNCTION: 0x00A41280
ReceiveUDPTask::~ReceiveUDPTask()
{
    delete unk18;
}
