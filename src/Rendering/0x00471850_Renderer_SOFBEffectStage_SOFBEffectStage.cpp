namespace Renderer {

class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation() {}
    virtual void Execute(void* objects);
};

class FrameBufferEventGroup {
public:
    virtual ~FrameBufferEventGroup() {}
    void RunOwnEvent();
};

class SOFBEffectStage : public ISubmissionOperation {
public:
    virtual ~SOFBEffectStage();
    virtual void Execute(void* objects);
    int pad4[2];
    FrameBufferEventGroup* eventGroup;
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
