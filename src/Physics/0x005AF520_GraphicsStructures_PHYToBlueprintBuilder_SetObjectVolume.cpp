// Candidate for 0x005AF520 GraphicsStructures::PHYToBlueprintBuilder::SetObjectVolume. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
struct VolumeHolder {
    int pad0[0x40];   // 0x00-0xFF
    float volume;     // 0x100
};

class Stub {
public:
    VolumeHolder* GetDword_0x0();
};

class PHYToBlueprintBuilder {
public:
    void SetObjectVolume(float value);
private:
    int unk0;
    Stub stub;        // at +0x4, passed as ecx
};
}

// FUNCTION: 0x005AF520
void GraphicsStructures::PHYToBlueprintBuilder::SetObjectVolume(float value)
{
    stub.GetDword_0x0()->volume = value;
}
