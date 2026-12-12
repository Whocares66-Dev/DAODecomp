// The original translation unit of the object 0x00A3BE40..0x00A3C9E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "FreeFunctions.h"

static inline void Accumulate(float *dest, double value)
{
    value += *dest;
    *dest = static_cast<float>(value);
}

// From src/Conversation/0x00A3C030_CutsceneShake_FillRandom.cpp
// FUNCTION: 0x00A3C030
void __cdecl CutsceneShake_FillRandom(float *out, int count)
{
    for (int i = 0; i < count; ++i)
        out[i] = static_cast<float>(rand() / 16383.5 - 1.0);
}

// From src/Conversation/0x00A3C0C0_CutsceneShake_CosineInterpolate.cpp
// FUNCTION: 0x00A3C0C0
float __cdecl CutsceneShake_CosineInterpolate(float a, float b, float x)
{
    float radians = x * 3.14159265f;
    x = static_cast<float>(cos(static_cast<double>(radians)));
    double f = (1.0 - x) * 0.5;
    return static_cast<float>(f * b + a * (1.0 - f));
}

// From src/Conversation/0x00A3C110_CutsceneShake_GaussianSmooth.cpp
// FUNCTION: 0x00A3C110
void __cdecl CutsceneShake_GaussianSmooth(int count, int width, float *noise, float *out)
{
    int i = 0;
    float fw = width * 0.01f;
    if (count > 0)
    {
        int n = width;
        n += width;
        float fn = static_cast<float>(width + width);
        do
        {
            float sum = 0.0f;
            int j = i;
            if (j < n)
            {
                int k = width;
                do
                {
                    float t = k * 0.01f;
                    t = t / fw;
                    t = -(t * t);
                    float e = static_cast<float>(exp(static_cast<double>(t)));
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

// FUNCTION: 0x00A3C1E0
void __cdecl CutsceneShake_MakeOctaveNoise(unsigned int seed, float frequency, bool correlated, float persistence,
                                           int octaves, float duration, float *table, int count)
{
    srand(seed);
    int *seeds = new int[octaves + 1];
    for (int i = 0; i <= octaves; ++i)
        seeds[i] = rand();
    memset(table, 0, count * sizeof(float));
    for (int k = 0; k <= octaves; ++k)
    {
        srand(seeds[k]);
        float freq = frequency * static_cast<float>(pow(2.0, k));
        float amp = pow(persistence, k);
        float step = 1.0f / freq;
        int n = static_cast<int>(duration / step) + 2;
        float *out = new float[n];
        CutsceneShake_FillRandom(out, n);
        if (correlated)
        {
            float *copy = new float[n];
            memcpy(copy, out, n * sizeof(float));
            for (int j = 1; j < n - 1; ++j)
            {
                const double right = copy[j + 1] * 0.25;
                const double middle = copy[j] * 0.5;
                const double left = copy[j - 1] * 0.25;
                out[j] = left + middle + right;
            }
            out[0] = copy[0] * 0.75 + copy[1] * 0.25;
            out[n - 1] = copy[n - 2] * 0.25 + copy[n - 1] * 0.75;
            delete[] copy;
        }
        for (int j = 0; j < count; ++j)
        {
            float t = j * 0.01f;
            int idx = static_cast<int>(t / step);
            float value = amp * CutsceneShake_CosineInterpolate(out[idx], out[idx + 1], (t - idx * step) / step);
            Accumulate(table + j, value);
        }
        delete[] out;
    }
    delete[] seeds;
}

// FUNCTION: 0x00A3C530
void CutsceneShake_MakeNoise(float start, float stop, unsigned int seed, float frequency, int noiseType,
                             bool correlated, float roughness, float rampIn, float rampOut, float **table,
                             unsigned int *count)
{
    float duration = stop - start;
    int n = 1 - static_cast<int>(duration / -0.01f);
    float *out = new float[n];
    switch (noiseType)
    {
    case 0:
        srand(seed);
        if (!correlated)
            CutsceneShake_FillRandom(out, n);
        else
        {
            int width = static_cast<int>(1.0 / (frequency * 0.01f));
            if (width <= 1)
                width = 1;
            int total = n + width * 2;
            float *noise = new float[total];
            CutsceneShake_FillRandom(noise, total);
            CutsceneShake_GaussianSmooth(n, width, noise, out);
            delete[] noise;
        }
        break;
    case 1:
        CutsceneShake_MakeOctaveNoise(seed, frequency, correlated, 0.0f, 0, duration, out, n);
        break;
    case 2:
        float a = static_cast<float>(1.0 / (frequency * 0.01f));
        float b = log(a);
        float c = static_cast<float>(log(2.0));
        int octaves = static_cast<int>(b / c) + 1;
        if (octaves >= 100)
            octaves = 100;
        else if (octaves <= 3)
            octaves = 3;
        CutsceneShake_MakeOctaveNoise(seed, frequency, correlated, roughness, octaves, duration, out, n);
        break;
    }
    if (rampIn > 0.001)
    {
        for (int i = 0; i < n && i * 0.01f < rampIn; ++i)
            out[i] *= static_cast<float>(static_cast<float>(i * 0.01f) / rampIn);
    }
    if (rampOut > 0.001)
    {
        for (int i = n - 1; i >= 0 && i * 0.01f > duration - rampOut; --i)
            out[i] *= static_cast<float>((duration - static_cast<float>(i * 0.01f)) / rampOut);
    }
    *count = n;
    *table = out;
}
