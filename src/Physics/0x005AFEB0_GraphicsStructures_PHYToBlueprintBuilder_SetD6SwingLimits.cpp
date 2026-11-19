class Physics {
public:
    void CopyJointLimitSoftDesc(float* dest, float* src);
};

__declspec(noinline) void Physics::CopyJointLimitSoftDesc(float* dest, float* src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetD6SwingLimits(float* a, float* b);
private:
    int pad0[10];
    char* unk28;
};
}

// FUNCTION: 0x005AFEB0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingLimits(float* a, float* b)
{
    if (unk28) {
        ((Physics*)this)->CopyJointLimitSoftDesc((float*)(unk28 + 0xc8), a);
        ((Physics*)this)->CopyJointLimitSoftDesc((float*)(unk28 + 0xd8), b);
    }
}
