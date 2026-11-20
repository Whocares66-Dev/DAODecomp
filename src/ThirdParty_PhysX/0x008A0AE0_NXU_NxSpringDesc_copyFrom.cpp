namespace NXU {
struct NxSpringDesc {
    float spring;
    float damper;
    float targetValue;
    void copyFrom(const NxSpringDesc& other, int unknown);
};
}

// FUNCTION: 0x008A0AE0
void NXU::NxSpringDesc::copyFrom(const NxSpringDesc& other, int unknown) {
    spring = other.spring;
    damper = other.damper;
    targetValue = other.targetValue;
}

