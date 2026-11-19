// Candidate for 0x0046F530 Renderer::SOSMStartPartition::Execute.

namespace Renderer {

struct ShadowMaps {
    static void StartPartition(void* partition);
};

class SOSMStartPartition {
public:
    virtual void Execute(void* objects);
    int pad0[2];
    void* unk0C;
};

}

// FUNCTION: 0x0046F530
void Renderer::SOSMStartPartition::Execute(void* objects)
{
    Renderer::ShadowMaps::StartPartition(this->unk0C);
}
