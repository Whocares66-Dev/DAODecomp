namespace Multithreading {
class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
};
}

class DADM {
public:
    bool StartService();
};

class StartDADMServiceTask : public Multithreading::Task {
public:
    virtual int Execute(int arg);
    char pad0[0x18 - 4];
    DADM* dadm;
    unsigned char started;
};

// FUNCTION: 0x004A56C0
int StartDADMServiceTask::Execute(int arg)
{
    if (this->dadm != 0) {
        this->started = this->dadm->StartService();
    }
    delete this;
    return 3;
}
