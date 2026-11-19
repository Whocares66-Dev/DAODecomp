// Candidate for 0x0052CF30 GraphicsStructures::SpeedTreeInstance::IsVisible. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    int pad0[2];
    unsigned char unk0 : 1;
    bool visible : 1;
    unsigned char rest : 6;
    bool IsVisible();
};
}

// FUNCTION: 0x0052CF30
bool GraphicsStructures::SpeedTreeInstance::IsVisible()
{
    return visible;
}
