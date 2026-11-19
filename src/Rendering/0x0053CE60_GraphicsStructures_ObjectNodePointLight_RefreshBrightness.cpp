#include <math.h>

namespace GraphicsStructures {

struct ColorVec {
    float g;
    float r;
    float b;
    float w;
};

class ObjectNodeLight {
public:
    void Color(ColorVec *out);
};

class ObjectNodePointLight {
public:
    char pad0[0x1b8];
    float brightness;
    void RefreshBrightness();
};

}

// FUNCTION: 0x0053CE60
void GraphicsStructures::ObjectNodePointLight::RefreshBrightness()
{
    GraphicsStructures::ColorVec c;
    c.g = 0.0f;
    c.r = 0.0f;
    c.b = 0.0f;
    reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(this)->Color(&c);
    brightness = (float)((fabs(c.b) + (fabs(c.g) + fabs(c.r))) / 3.0);
}
