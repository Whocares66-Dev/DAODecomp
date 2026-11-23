#pragma once
#include "Renderer/ISubmissionOperation.h"
#include "Renderer/FrameBufferEffects.h"
namespace Renderer {

class SOFBEffectEventTrigger : public ISubmissionOperation {
public:
    SOFBEffectEventTrigger(int kind, int event);
    virtual void Execute();
    void Execute(void* objects);
    virtual void Get();
    int unk0C;
};
}
