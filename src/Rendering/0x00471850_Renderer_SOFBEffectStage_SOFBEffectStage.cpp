#include "Renderer/FrameBufferEventGroup.h"  // verified class header (tools/adopt.py)
namespace Renderer {

class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation() {}
    virtual void Execute(void* objects);
};

class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect() {}
};

class SOFBEffectStage : public ISubmissionOperation {
public:
    virtual ~SOFBEffectStage();
    virtual void Execute(void* objects);
    int pad4[2];
    FrameBufferEffect* eventGroup;
    unsigned char enabled;
};

}

// FUNCTION: 0x00471850
Renderer::SOFBEffectStage::~SOFBEffectStage()
{
    if (this->eventGroup) {
        delete this->eventGroup;
        this->eventGroup = 0;
    }
}
