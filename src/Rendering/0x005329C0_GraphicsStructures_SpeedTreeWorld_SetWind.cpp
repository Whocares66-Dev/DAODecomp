// Candidate for 0x005329C0 GraphicsStructures::SpeedTreeWorld::SetWind. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class SpeedTreeWorld {
public:
    int unk0;
    void* unk4;
    void UpdateWindProxies();
    void SetWind(void* wind);
};
}

// FUNCTION: 0x005329C0
void GraphicsStructures::SpeedTreeWorld::SetWind(void* wind)
{
    unk4 = wind;
    UpdateWindProxies();
}
