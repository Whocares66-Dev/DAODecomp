// Candidate for 0x0046F440 Renderer::SOFBEffectEventTrigger::Execute. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {

struct FrameBufferEffects {
    static void TriggerEvent(int event);
};

class SOFBEffectEventTrigger {
public:
    virtual void Execute(void* objects);
    int pad0[2];
    int unk0C;
};

}

// FUNCTION: 0x0046F440
void Renderer::SOFBEffectEventTrigger::Execute(void* objects)
{
    Renderer::FrameBufferEffects::TriggerEvent(this->unk0C);
}
