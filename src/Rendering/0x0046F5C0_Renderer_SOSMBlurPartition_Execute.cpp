// Candidate for 0x0046F5C0 Renderer::SOSMBlurPartition::Execute. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {

struct ShadowMaps {
    static void BlurPartition(void* partition);
};

class SOSMBlurPartition {
public:
    virtual void Execute(void* objects);
    int pad0[2];
    void* partition;
};

}

// FUNCTION: 0x0046F5C0
void Renderer::SOSMBlurPartition::Execute(void* objects)
{
    Renderer::ShadowMaps::BlurPartition(this->partition);
}
