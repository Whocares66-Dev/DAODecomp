// Candidate for 0x0046F560 Renderer::SOSMStopPartition::Execute.

namespace Renderer {

struct ShadowMaps {
    static void StopPartition();
};

class SOSMStopPartition {
public:
    virtual void Execute(void* objects);
};

}

// FUNCTION: 0x0046F560
void Renderer::SOSMStopPartition::Execute(void* objects)
{
    Renderer::ShadowMaps::StopPartition();
}
