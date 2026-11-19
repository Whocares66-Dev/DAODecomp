#include <math.h>
#include <xmmintrin.h>

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    float* GetYAxis(float* out);
    static float Pitch(Quaternion* q);
};

// FUNCTION: 0x004EE370
float Quaternion::Pitch(Quaternion* q)
{
    static __declspec(align(16)) float s_yAxis[4];
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_yAxis[0] = 0.0f;
        s_yAxis[1] = 0.0f;
        s_yAxis[2] = 0.0f;
    }
    __declspec(align(16)) Quaternion axis;
    float* p = q->GetYAxis((float*)&axis);
    *(__m128*)s_yAxis = *(__m128*)p;
    float y = s_yAxis[1];
    float x = s_yAxis[0];
    double z = s_yAxis[2];
    float yy = y * y;
    float xx = x * x;
    float s = yy + xx;
    float len = (float)sqrt((double)s);
    double r = atan2(z, (double)len);
    return (float)((float)r * 57.29582595825195);
}
