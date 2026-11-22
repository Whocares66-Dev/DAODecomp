#pragma once
#include "Renderer/FrameBufferEffects.h"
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
class SOFBEffectEventTrigger : public ISubmissionOperation {
public:
    SOFBEffectEventTrigger(int kind, int event);
    virtual void Execute(void* objects);
    virtual void Get();
    int unk0C;
};
}
