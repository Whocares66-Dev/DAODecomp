#pragma once

namespace Renderer {
class ISubmissionOperation {
public:
    __declspec(noinline) ISubmissionOperation(int flag);
    virtual ~ISubmissionOperation();
    virtual void Execute(void* objects);
    virtual void ExecuteOnObject(void* object);
    virtual void Get(void* attribute);
    int a, b;
};

class SOSMResetInvisibles : public ISubmissionOperation {
public:
    SOSMResetInvisibles();
    virtual void ExecuteOnObject(void* object);
    virtual void Get(void* attribute);
};
}
