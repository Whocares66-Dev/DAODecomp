#include <math.h>

class Audio {
public:
    static float __stdcall DecibelsToGain(float decibels);
    static float __stdcall VolumeSliderToDecibels(float slider);
};

extern float DAT_00AE7110;

// FUNCTION: 0x005B6110
float __stdcall Audio::DecibelsToGain(float decibels)
{
    float t = decibels / 20.0;
    float g = (float)pow(10.0, (double)t);
    *(volatile float*)&g = g;
    if (DAT_00AE7110 >= g) {
        volatile float z = 0.0f;
        return z;
    }
    if (g > 1.0f) {
        volatile float o = 1.0f;
        return o;
    }
    return g;
}
