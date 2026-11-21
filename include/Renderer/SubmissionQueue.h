#pragma once

#pragma intrinsic(_ReadWriteBarrier)

namespace Renderer {
class SubmissionQueue {
public:
    virtual ~SubmissionQueue();  // slot 0, 0x0046D250
    virtual void AddAll(void * items) = 0;
    virtual void Submit(void * item) = 0;
    virtual void Remove() = 0;
    virtual void Render(void * drawContext) = 0;
    virtual void Clear() = 0;
    SubmissionQueue(int type);
    static void * Create(int type);
    int unk4;  // +0x4 own, 2 files
};
}

