class Physics {
public:
    void CopyJointSpringDesc(float* dest, float* src);
};

__declspec(noinline) void Physics::CopyJointSpringDesc(float* dest, float* src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetRevoluteLimits(float* a, float* b);
private:
    int pad0[10];
    char* unk28;
};
}

// FUNCTION: 0x005AFF50
void GraphicsStructures::PHYToBlueprintBuilder::SetRevoluteLimits(float* a, float* b)
{
    if (unk28) {
        ((Physics*)this)->CopyJointSpringDesc((float*)(unk28 + 0xa0), a);
        ((Physics*)this)->CopyJointSpringDesc((float*)(unk28 + 0xac), b);
    }
}
