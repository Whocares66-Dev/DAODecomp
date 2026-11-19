namespace Physics {
__declspec(noinline) void __fastcall CopyJointLimitSoftDesc(void* self, void* unused, float* dest, float* src)
{
    dest[0] = src[0];
    dest[1] = src[1];
}
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetD6TwistLimits(float* a, float* b);
private:
    int pad0[10];
    char* data28;
};
}

// FUNCTION: 0x005AFEF0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6TwistLimits(float* a, float* b)
{
    if (data28) {
        Physics::CopyJointLimitSoftDesc(this, this, (float*)(data28 + 0xe8), a);
        Physics::CopyJointLimitSoftDesc(this, this, (float*)(data28 + 0xf8), b);
    }
}
