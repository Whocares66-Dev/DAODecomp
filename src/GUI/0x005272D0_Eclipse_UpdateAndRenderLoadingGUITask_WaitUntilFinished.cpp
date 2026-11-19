namespace Multithreading {
void Yield();

class Task {
public:
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
};
}

namespace Eclipse {
class UpdateAndRenderLoadingGUITask : public Multithreading::Task {
public:
    virtual ~UpdateAndRenderLoadingGUITask();
    virtual int RunInline();
    virtual int Execute(float unused);
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    void WaitUntilFinished();
private:
    int pad0[5];
    bool unk18;
};
}

// FUNCTION: 0x005272D0
void Eclipse::UpdateAndRenderLoadingGUITask::WaitUntilFinished()
{
    while (!unk18) {
        Multithreading::Yield();
    }
}
