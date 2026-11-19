// Candidate for 0x0045D6F0 Renderer::FBICopyTargetToTarget::FBICopyTargetToTarget.

class RenderTargetObj {
public:
    char pad0[0x28];
    bool ready;         // +0x28
    char pad1[0x54 - 0x29];
    int handle;         // +0x54
};

namespace Renderer {

class FBIState {
public:
    FBIState() { enabled = false; unk8 = 7; }
    bool enabled;       // +0x00 (+0x04 in the instruction)
    char pad1[3];
    int unk8;           // +0x04 (+0x08 in the instruction)
};

class FBICopyTargetToTarget : public FBIState {
public:
    FBICopyTargetToTarget(RenderTargetObj* s, RenderTargetObj* d, int f);
    virtual ~FBICopyTargetToTarget() {}
    virtual void Execute();
    virtual void Refresh();
    RenderTargetObj* src; // +0x0C
    RenderTargetObj* dst; // +0x10
    int param;            // +0x14
};

}

// FUNCTION: 0x0045D6F0
Renderer::FBICopyTargetToTarget::FBICopyTargetToTarget(RenderTargetObj* s, RenderTargetObj* d, int f)
{
    if (s != 0 && d != 0 && s->ready && d->ready) {
        this->dst = d;
        this->src = s;
        this->param = f;
        this->enabled = true;
    }
}
