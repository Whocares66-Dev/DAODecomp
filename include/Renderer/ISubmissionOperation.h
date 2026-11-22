#pragma once

namespace Renderer {
class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation();
    virtual void Execute();
    virtual void ExecuteOnObject();
    virtual void Get();

    ISubmissionOperation(void* arg);
    static ISubmissionOperation* Create(int type, void* a, void* b, void* c);

    int unk4;
    void* unk8;
};
}
