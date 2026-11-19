namespace Physics {
__declspec(noinline) void __fastcall CopyJointSpringDesc(void* unused, void* unused2, float* dest, float* src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetSphericalTwistLimits(float* a, float* b);
private:
    int pad0[10];
    void* unk28;
};
}

// FUNCTION: 0x005AFFB0
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalTwistLimits(float* a, float* b)
{
    if (unk28 != 0) {
        Physics::CopyJointSpringDesc(this, this, (float*)((char*)unk28 + 0xb4), a);
        a = (float*)((char*)unk28 + 0xc0);
        Physics::CopyJointSpringDesc(this, this, a, b);
    }
}
