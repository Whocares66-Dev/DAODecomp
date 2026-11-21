void* operator_new(unsigned int size);

namespace Renderer {
class ISubmissionSwitch {
public:
    ISubmissionSwitch() {}
    virtual ~ISubmissionSwitch();
    virtual void IsEnabled();
    virtual void vf08() = 0;
    static void* Create(int type);
};

class SSShadowsEnabled : public ISubmissionSwitch {
public:
    SSShadowsEnabled() : unk04(0) {}
    virtual ~SSShadowsEnabled();
    virtual void IsEnabled();
    virtual void vf08();
    int unk04;
};

class SSFBEffectsEnabled : public ISubmissionSwitch {
public:
    SSFBEffectsEnabled() : unk04(0) {}
    virtual ~SSFBEffectsEnabled();
    virtual void IsEnabled();
    virtual void vf08();
    int unk04;
};
}

// FUNCTION: 0x0046F680
void* Renderer::ISubmissionSwitch::Create(int type)
{
    ISubmissionSwitch* result = 0;
    switch (type) {
    case 0: result = new SSShadowsEnabled(); break;
    case 1: result = new SSFBEffectsEnabled(); break;
    }
    return result;
}
