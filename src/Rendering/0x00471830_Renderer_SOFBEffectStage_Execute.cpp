// Candidate for 0x00471830 Renderer::SOFBEffectStage::Execute.

namespace Renderer {

class FrameBufferEventGroup {
public:
    void RunOwnEvent();
};

class SOFBEffectStage {
public:
    virtual void Execute(void* objects);
    int pad4[3];
    FrameBufferEventGroup* eventGroup;
    unsigned char enabled;
};

}

// FUNCTION: 0x00471830
void Renderer::SOFBEffectStage::Execute(void* objects)
{
    if (this->enabled != 0) {
        this->eventGroup->RunOwnEvent();
    }
}
