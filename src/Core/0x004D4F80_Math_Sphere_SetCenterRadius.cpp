// Candidate for 0x004D4F80 Math::Sphere::SetCenterRadius.

namespace Math {
struct Sphere {
    char pad0[0x10];
    float centerX;
    float centerY;
    float centerZ;
    float unk1C;
    float radius;
    void SetCenterRadius(const void* centerRadius);
};
}

// FUNCTION: 0x004D4F80
void Math::Sphere::SetCenterRadius(const void* centerRadius)
{
    const float* p = (const float*)centerRadius;
    centerX = p[0];
    centerY = p[1];
    centerZ = p[2];
    radius = p[3];
}
