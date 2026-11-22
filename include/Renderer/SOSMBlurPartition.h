#pragma once

namespace Renderer {
class ISubmissionOperation {
public:
    ISubmissionOperation(void* unused);
    virtual ~ISubmissionOperation();
    virtual void Execute(void* objects);
    virtual void ExecuteOnObject(void* object);
    virtual void Get(void* attribute);
    int unk4;
    int unk8;
};
}

namespace Renderer {
class SOSMBlurPartition : public Renderer::ISubmissionOperation {
public:
    virtual void Execute(void* objects);  // override slot 1, matched, 0x0046F5C0
    SOSMBlurPartition(void* partition);
    virtual void Get(void* attribute);
    void* partition;
};
}

