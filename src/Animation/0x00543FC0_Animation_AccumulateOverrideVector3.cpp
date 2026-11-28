#include <xmmintrin.h>

class Animation
{
  public:
    float *GetNeutralVector3();
    void AccumulateWeightedVector3(void *accum, void *sample, float *totalWeight, float weight);
    void *SampleVector3Track(void *out, unsigned int time, unsigned short *cache, void *entry);

    float AccumulateOverrideVector3(void *out, void *entries, unsigned int count, void *tracks, unsigned int base);
};

struct Vec4f
{
    float x, y, z, w;
};

// FUNCTION: 0x00543FC0
float Animation::AccumulateOverrideVector3(void *out, void *entries, unsigned int count, void *tracks,
                                           unsigned int base)
{
    Vec4f sample;
    float total;
    Vec4f scratch;
    float *n = GetNeutralVector3();
    sample.x = n[0];
    sample.y = n[1];
    sample.z = n[2];
    total = 0.0f;
    *(__m128 *)out = *(__m128 *)GetNeutralVector3();
    if (count > 0)
    {
        float *p = (float *)((char *)entries + 0xc);
        unsigned int remaining = count;
        do
        {
            float weight = *p;
            int idx = *(unsigned short *)(p + 1);
            if (idx != -1 && weight > 0.0f)
            {
                unsigned int *track = (unsigned int *)((char *)tracks + (idx + base) * 8);
                Animation *keys = (Animation *)track[0];
                if (keys != 0)
                {
                    *(__m128 *)&sample = *(__m128 *)keys->SampleVector3Track(
                        &scratch, *(unsigned short *)((char *)p + 6), (unsigned short *)(track + 1), p - 3);
                    AccumulateWeightedVector3(out, &sample, &total, weight);
                }
            }
            p += 5;
            remaining--;
        } while (remaining != 0);
    }
    return total;
}
