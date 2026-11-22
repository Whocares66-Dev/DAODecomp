#pragma once

namespace Renderer {
class ISubmissionOperation {
public:
    ISubmissionOperation(int kind);
    virtual ~ISubmissionOperation();
    virtual void Execute(void* objects);
    virtual void ExecuteOnObject(void* object);
    virtual void Get(void* attribute);
    int kind;
    void* unk8;
};

class SOSMStopPartition : public ISubmissionOperation {
public:
    SOSMStopPartition();
    virtual void Execute(void* objects);
    virtual void Get(void* attribute);
};
}
