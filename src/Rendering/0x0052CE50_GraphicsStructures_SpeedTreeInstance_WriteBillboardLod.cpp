// Candidate for 0x0052CE50 GraphicsStructures::SpeedTreeInstance::WriteBillboardLod. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    int pad0[0x1C];
    float billboardFade;
    void WriteBillboardLod(void* vertices);
};
}

// FUNCTION: 0x0052CE50
void GraphicsStructures::SpeedTreeInstance::WriteBillboardLod(void* vertices)
{
    float* v = (float*)vertices;
    v[0x1C / 4] = billboardFade;
    v[0x6C / 4] = billboardFade;
    v[0xBC / 4] = billboardFade;
    v[0x10C / 4] = billboardFade;
}
