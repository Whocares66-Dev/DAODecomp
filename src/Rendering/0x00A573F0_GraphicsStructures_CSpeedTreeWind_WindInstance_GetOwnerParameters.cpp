// Candidate for 0x00A573F0 GraphicsStructures::CSpeedTreeWind::WindInstance::GetOwnerParameters. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {

struct ClothParameters {
    int unk[16];
};

class CSpeedTreeWind {
public:
    class WindInstance;
    char pad0[0x90];
    ClothParameters clothParameters;
};

class CSpeedTreeWind::WindInstance {
public:
    char pad0[4];
    CSpeedTreeWind* owner;
    void* GetOwnerParameters();
};
}

// FUNCTION: 0x00A573F0
void* GraphicsStructures::CSpeedTreeWind::WindInstance::GetOwnerParameters()
{
    return &owner->clothParameters;
}
