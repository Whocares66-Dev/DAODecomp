#include <math.h>

class GraphicsStructures {
public:
    static void __cdecl BuildCircleVertices(const float* centre, float radius, int count, float* out);
};

// FUNCTION: 0x005558A0
void __cdecl GraphicsStructures::BuildCircleVertices(const float* centre, float radius, int count, float* out)
{
    float step = (float)(6.2831854820251465 / count);
    int i = 0;
    if (i < count) {
        float* p = out + 2;
        do {
            float angle = (float)i * step;
            float s = (float)sinf(angle);
            p[-2] = s * radius + centre[0];
            p[-1] = (float)cosf(angle) * radius + centre[1];
            p[0] = centre[2];
            p += 3;
        } while (++i < count);
    }
}
