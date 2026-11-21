#pragma once

namespace Renderer {
class ISubmissionSwitch {
public:
    virtual ~ISubmissionSwitch();
    virtual int IsEnabled();
    virtual void vf08() = 0;
};

class SSShadowsEnabled : public ISubmissionSwitch {
public:
    virtual ~SSShadowsEnabled();
    virtual int IsEnabled();
    virtual void vf08();
    int unk04;
};
}
