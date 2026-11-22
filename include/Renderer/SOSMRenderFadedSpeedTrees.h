#pragma once

namespace Renderer {
class ISubmissionOperation {
public:
    __declspec(noinline) ISubmissionOperation(void* arg);
    virtual ~ISubmissionOperation();
    virtual void Execute(void* objects);
    virtual void ExecuteOnObject(void* objects);
    virtual void Get(void* objects);

    int unk4;
    void* unk8;
};
}

namespace Renderer {
class SOSMRenderFadedSpeedTrees : public Renderer::ISubmissionOperation {
public:
    virtual void Execute(void* objects);  // override slot 1, matched, 0x0046F590
    SOSMRenderFadedSpeedTrees();
    virtual void Get(void* objects);
};
}
