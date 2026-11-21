#pragma once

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

namespace Eclipse {
class UpdateAndRenderLoadingGUITask : public Multithreading::Task {
public:
    virtual ~UpdateAndRenderLoadingGUITask();
    virtual int RunInline();
    virtual int Execute(float unused);
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
    void WaitUntilFinished();
    static const float kStep;
    int pad0[5];
    bool unk18;  // +0x18 own, 1 files; also: bool flag18 (used, 1 files)
};
}

