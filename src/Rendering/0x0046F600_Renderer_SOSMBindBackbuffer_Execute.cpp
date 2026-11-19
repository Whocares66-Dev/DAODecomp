// Candidate for 0x0046F600 Renderer::SOSMBindBackbuffer::Execute.

namespace Renderer {

struct ShadowMaps {
    static void BindBackbuffer();
};

class SOSMBindBackbuffer {
public:
    virtual void Execute(void* objects);
};

}

// FUNCTION: 0x0046F600
void Renderer::SOSMBindBackbuffer::Execute(void* objects)
{
    Renderer::ShadowMaps::BindBackbuffer();
}
