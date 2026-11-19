// Candidate for 0x00503B50 Graphics::MaterialPass::FindStateBlockEntry. Check: python tools/daocheck.py <this file>

namespace Graphics {
class MaterialState {
public:
    void* FindDeviceState(int state);
};
}

class Stub {
public:
    Graphics::MaterialState* GetDword_0x0();
};

namespace Graphics {
class MaterialPass {
public:
    char pad0[0x54];
    Stub gate;
    void* FindStateBlockEntry(int state);
};
}

// FUNCTION: 0x00503B50
void* Graphics::MaterialPass::FindStateBlockEntry(int state)
{
    return gate.GetDword_0x0()->FindDeviceState(state);
}
