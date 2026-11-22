#pragma once

namespace Renderer {
class ISubmissionOperation {
public:
    int kind;
    __declspec(noinline) ISubmissionOperation(int k);
    virtual ~ISubmissionOperation();
    virtual void Execute(void* objects);
    virtual void ExecuteOnObject(void* object);
    virtual void Get(void* attribute);
};
}

namespace Renderer {
class SOSMBindBackbuffer : public Renderer::ISubmissionOperation {
    int unk8;
public:
    virtual void Execute(void* objects);  // override slot 1, matched, 0x0046F600
    SOSMBindBackbuffer();
    virtual void Get(void* attribute);
};
}


