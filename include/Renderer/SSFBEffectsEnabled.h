#pragma once

namespace Renderer {
class ISubmissionSwitch {
public:
    virtual ~ISubmissionSwitch();
    virtual bool IsEnabled();
    virtual void vf08() = 0;
};
class SSFBEffectsEnabled : public ISubmissionSwitch {
public:
    virtual ~SSFBEffectsEnabled();
    virtual bool IsEnabled();
    virtual void vf08();
    int unk04;
};
}
