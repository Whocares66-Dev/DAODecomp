namespace Math {
class AABB {
public:
    int pad0[0x110 / 4];
    float a110;
    float a114;
    float a118;
    int pad1[(0x120 - 0x11C) / 4];
    float a120;
    float a124;
    float a128;
    void UpdateCenter();
    void Merge(float* min3, float* max3);
};
}

// FUNCTION: 0x004D2EB0
void Math::AABB::Merge(float* min3, float* max3)
{
    float fVar1;
    if (a110 < min3[0]) {
        fVar1 = a110;
    } else {
        fVar1 = min3[0];
    }
    a110 = fVar1;
    if (a114 < min3[1]) {
        fVar1 = a114;
    } else {
        fVar1 = min3[1];
    }
    a114 = fVar1;
    if (a118 < min3[2]) {
        fVar1 = a118;
    } else {
        fVar1 = min3[2];
    }
    a118 = fVar1;
    if (a120 > max3[0]) {
        fVar1 = a120;
    } else {
        fVar1 = max3[0];
    }
    a120 = fVar1;
    if (a124 > max3[1]) {
        fVar1 = a124;
    } else {
        fVar1 = max3[1];
    }
    a124 = fVar1;
    if (a128 > max3[2]) {
        fVar1 = a128;
    } else {
        fVar1 = max3[2];
    }
    a128 = fVar1;
    UpdateCenter();
}
