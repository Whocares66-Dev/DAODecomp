// The original translation unit of the object 0x00A3BE40..0x00A3C9E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "FreeFunctions.h"

// From src/Conversation/0x00A3C030_CutsceneShake_FillRandom.cpp
// FUNCTION: 0x00A3C030
void __cdecl CutsceneShake_FillRandom(float *out, int count)
{
    for (int i = 0; i < count; ++i)
        out[i] = static_cast<float>(rand() / (RAND_MAX * 0.5) - 1.0);
}

// From src/Conversation/0x00A3C0C0_CutsceneShake_CosineInterpolate.cpp
// FUNCTION: 0x00A3C0C0
float __cdecl CutsceneShake_CosineInterpolate(float a, float b, float x)
{
    const float radians = x * 3.14159265f;
    const double f = (1.0 - cos(radians)) * 0.5;
    return static_cast<float>(f * b + a * (1.0 - f));
}

// From src/Conversation/0x00A3C110_CutsceneShake_GaussianSmooth.cpp
// FUNCTION: 0x00A3C110
void __cdecl CutsceneShake_GaussianSmooth(int count, int width, float *noise, float *out)
{
    int i = 0;
    const float windowRadius = width * 0.01f;
    if (count > 0)
    {
        int windowEnd = width * 2;
        const int sampleCount = width * 2;
        do
        {
            float sum = 0.0f;
            int j = i;
            if (j < windowEnd)
            {
                int k = width;
                do
                {
                    const float offset = k * 0.01f;
                    const float normalizedOffset = offset / windowRadius;
                    const float weight = exp(-(normalizedOffset * normalizedOffset));
                    sum = weight * noise[j] + sum;
                    --k;
                    ++j;
                } while (j < windowEnd);
            }
            out[i] = sum / sampleCount;
            ++i;
            ++windowEnd;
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
            table[j] += value;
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
        const float samplesPerCycle = 1.0f / (frequency * 0.01f);
        int octaves = static_cast<int>(log(samplesPerCycle) / log(2.0f)) + 1;
        if (octaves >= 100)
            octaves = 100;
        else if (octaves <= 3)
            octaves = 3;
        CutsceneShake_MakeOctaveNoise(seed, frequency, correlated, roughness, octaves, duration, out, n);
        break;
    }
    const double minRampDuration = 0.001;
    if (rampIn > minRampDuration)
    {
        for (int i = 0; i < n && i * 0.01f < rampIn; ++i)
        {
            const float time = i * 0.01f;
            const float weight = time / rampIn;
            out[i] *= weight;
        }
    }
    if (rampOut > minRampDuration)
    {
        for (int i = n - 1; i >= 0 && i * 0.01f > duration - rampOut; --i)
        {
            const float time = i * 0.01f;
            const float weight = (duration - time) / rampOut;
            out[i] *= weight;
        }
    }
    *count = n;
    *table = out;
}
