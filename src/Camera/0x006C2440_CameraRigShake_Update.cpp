#include <math.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vec4f {
    float x, y, z, w;
};

class CameraRigShake {
public:
    float frequencyX;
    float frequencyY;
    float amplitudeX;
    float amplitudeY;
    float elapsed;
    float length;
    int pad0[2];
    Vec4f offset;
    void Update(float dt);
};

// FUNCTION: 0x006C2440
void CameraRigShake::Update(float dt)
{
    if (elapsed < length) {
        float ratio = elapsed / length;
        if (ratio >= 1.0f) {
            elapsed = length;
            Vec4f z;
            z.x = 0.0f;
            z.y = 0.0f;
            z.z = 0.0f;
            *(__m128*)&offset = *(__m128*)&z;
        } else {
            double d = 1.0 - ratio;
            float ang = frequencyX * ratio;
            float s = (float)sin((double)ang);
            float ax = (float)(amplitudeX * d);
            offset.x = s * ax;
            float cang = frequencyY * ratio;
            float c = (float)cos((double)cang);
            float ay = (float)(amplitudeY * d);
            offset.y = c * ay;
            offset.z = 0.0f;
            elapsed = dt + elapsed;
        }
    }
}
