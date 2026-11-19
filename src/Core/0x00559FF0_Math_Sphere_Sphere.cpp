namespace Math {
class Sphere {
public:
    virtual ~Sphere();
    int pad0[3];
    float centerX;
    float centerY;
    float centerZ;
    float unk1C;
    float radius;
    Sphere(const void* center, const void* radius);
};
}

// FUNCTION: 0x00559FF0
Math::Sphere::Sphere(const void* center, const void* radius)
{
    const float* c = (const float*)center;
    const float* r = (const float*)radius;
    centerX = c[0];
    centerY = c[1];
    centerZ = c[2];
    this->radius = *r;
}
