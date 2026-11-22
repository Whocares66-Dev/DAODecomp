#pragma once

namespace Renderer {
class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation();
    virtual void Execute(void* objects);
    virtual void ExecuteOnObject();
    virtual void Get();

    ISubmissionOperation(void* arg);

    int unk4;
    void* unk8;
};

class SOSMStartPartition : public ISubmissionOperation {
public:
    SOSMStartPartition(int partition);
    virtual void Execute(void* objects);
    virtual void Get();
    union {
        int partition;
        void* unk0C;
    };
};
}
