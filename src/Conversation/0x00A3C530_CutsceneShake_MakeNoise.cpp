#include <math.h>
#include <stdlib.h>
void CutsceneShake_FillRandom(float*, int);
void CutsceneShake_GaussianSmooth(int,int,float*,float*);
void CutsceneShake_MakeOctaveNoise(unsigned int,float,bool,float,int,float,float*,int);
// FUNCTION: 0x00A3C530
void CutsceneShake_MakeNoise(float start, float stop, unsigned int seed, float frequency, int noiseType, bool correlated, float roughness, float rampIn, float rampOut, float** table, unsigned int* count)
{
    float duration = stop - start;
    int n = 1 - (int)(duration / -0.009999999776482582);
    float* out = new float[n];
    switch (noiseType) {
    case 0:
        srand(seed);
        if (!correlated) CutsceneShake_FillRandom(out, n);
        else {
            int width = (int)(1.0 / (frequency * 0.009999999776482582));
            if (width <= 1) width = 1;
            int total = n + width * 2;
            float* noise = new float[total];
            CutsceneShake_FillRandom(noise, total);
            CutsceneShake_GaussianSmooth(n, width, noise, out);
            delete[] noise;
        }
        break;
    case 1:
        CutsceneShake_MakeOctaveNoise(seed, frequency, correlated, 0.0f, 0, duration, out, n);
        break;
    case 2:
        float a = (float)(1.0 / (frequency * 0.009999999776482582));
        float b = (float)log(a);
        float c = (float)log(2.0);
        int octaves = (int)(b / c) + 1;
        if (octaves >= 100) octaves = 100;
        else if (octaves <= 3) octaves = 3;
        CutsceneShake_MakeOctaveNoise(seed, frequency, correlated, roughness, octaves, duration, out, n);
        break;
    }
    if (rampIn > 0.001) {
        for (int i = 0; i < n && i * 0.009999999776482582 < rampIn; ++i)
            out[i] *= (float)((float)(i * 0.009999999776482582) / rampIn);
    }
    if (rampOut > 0.001) {
        for (int i = n - 1; i >= 0 && i * 0.009999999776482582 > duration - rampOut; --i)
            out[i] *= (float)((duration - (float)(i * 0.009999999776482582)) / rampOut);
    }
    *count = n;
    *table = out;
}


