#include "CameraRigShake.h"

// From src/Camera/0x006C2440_CameraRigShake_Update.cpp
// FUNCTION: 0x006C2440
void CameraRigShake::Update(float dt)
{
    if (elapsed < length)
    {
        float ratio = elapsed / length;
        if (ratio >= 1.0f)
        {
            elapsed = length;
            Math::Vector4f z;
            z.x = 0.0f;
            z.y = 0.0f;
            z.z = 0.0f;
            *(__m128 *)&offset = *(__m128 *)&z;
        }
        else
        {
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
