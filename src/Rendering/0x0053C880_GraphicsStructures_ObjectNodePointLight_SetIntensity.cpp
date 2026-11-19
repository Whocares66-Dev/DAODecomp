// Candidate for 0x0053C880 GraphicsStructures::ObjectNodePointLight::SetIntensity. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ObjectNodePointLight {
public:
    int pad0[0x1b4 / 4];
    float intensity;
    void SetIntensity(float intensity);
};
}

// FUNCTION: 0x0053C880
void GraphicsStructures::ObjectNodePointLight::SetIntensity(float intensity)
{
    this->intensity = intensity;
}
