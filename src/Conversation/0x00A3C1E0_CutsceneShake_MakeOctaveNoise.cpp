#include <stdlib.h>
#include <string.h>
#include <math.h>
namespace ECMemory { void __cdecl Free(void*); }
void __cdecl CutsceneShake_FillRandom(float*, int);
float __cdecl CutsceneShake_CosineInterpolate(float, float, float);
__forceinline void Accumulate(float* dest, double value) { value += *dest; *dest = (float)value; }
// FUNCTION: 0x00A3C1E0
void __cdecl CutsceneShake_MakeOctaveNoise(unsigned int seed, float frequency, bool correlated, float persistence, int octaves, float duration, float* table, int count)
{
    srand(seed);
    int* seeds = new int[octaves + 1];
    for (int i = 0; i <= octaves; ++i) seeds[i] = rand();
    memset(table, 0, count * sizeof(float));
    for (int k = 0; k <= octaves; ++k) {
        srand(seeds[k]);
        float freq = frequency * (float)pow(2.0, k);
        float amp = (float)pow(persistence, k);
        float step = 1.0f / freq;
        int n = (int)(duration / step) + 2;
        float* out = new float[n];
        CutsceneShake_FillRandom(out, n);
        if (correlated) {
            float* copy = new float[n];
            memcpy(copy, out, n * sizeof(float));
            for (int j = 1; j < n - 1; ++j)
                out[j] = copy[j - 1] * 0.25 + copy[j] * 0.5 + copy[j + 1] * 0.25;
            out[0] = copy[0] * 0.75 + copy[1] * 0.25;
            out[n - 1] = copy[n - 2] * 0.25 + copy[n - 1] * 0.75;
            delete[] copy;
        }
        for (int j = 0; j < count; ++j) {
            float t = (float)(j * 0.009999999776482582);
            int idx = (int)(t / step);
            volatile float value = amp * CutsceneShake_CosineInterpolate(out[idx], out[idx+1], (t - idx * step) / step);
            Accumulate(table + j, value);
        }
        delete[] out;
    }
    delete[] seeds;
}




