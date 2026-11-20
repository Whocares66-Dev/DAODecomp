#include <math.h>

// FUNCTION: 0x00A3C110
void __cdecl CutsceneShake_GaussianSmooth(int count, int width, float *noise, float *out)
{
    int i = 0;
    float fw = (float)((double)width * 0.009999999776482582);
    if (count > 0) {
        int n = width; n += width;
        float fn = (float)(width + width);
        do {
            float sum = 0.0f;
            int j = i;
            if (j < n) {
              int k = width;
              do {
                float t = (float)((double)k * 0.009999999776482582);
                t = t / fw;
                t = -(t * t);
                float e = (float)exp((double)t);
                sum = e * noise[j] + sum;
                --k;
                ++j;
              } while (j < n);
            }
            out[i] = sum / fn;
            ++i;
            ++n;
        } while (i < count);
    }
}


