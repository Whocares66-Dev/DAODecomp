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

namespace ECResMan {
class DeleteSourceTask : public Multithreading::Task {
public:
    virtual int Execute(float unused);
    int pad4[5];
    void* unk18;
};
}

// FUNCTION: 0x00A67AD0
int ECResMan::DeleteSourceTask::Execute(float unused)
{
    if (unk18 != 0) {
        delete static_cast<Multithreading::Task*>(unk18);
    }
    delete this;
    return 3;
}
