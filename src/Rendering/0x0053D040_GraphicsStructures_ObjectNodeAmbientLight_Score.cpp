#include <math.h>

namespace GraphicsStructures {
class ObjectNodeLight {
public:
    int pad[0x184 / 4];
    float score;
    void Color(float *out);
};

class ObjectNodeAmbientLight : public GraphicsStructures::ObjectNodeLight {
public:
    void Score(void *position, float size, int room, int otherRoom);
};
}

static __forceinline double AbsSum2(float a, float b)
{
    return (float)fabs(a) + (float)fabs(b);
}

// FUNCTION: 0x0053D040
void GraphicsStructures::ObjectNodeAmbientLight::Score(void *position, float size, int room, int otherRoom)
{
    struct { float x, y, z, w; } c;
    c.x = 0.0f;
    c.y = 0.0f;
    c.z = 0.0f;
    ((GraphicsStructures::ObjectNodeLight *)this)->Color(&c.x);
    this->score = (AbsSum2(c.x, c.y) + (float)fabs(c.z)) / 3.0;
}
