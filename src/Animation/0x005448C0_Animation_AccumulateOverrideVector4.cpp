struct Vec4
{
    float x, y, z, w;
};
class Animation
{
  public:
    struct Track
    {
        Animation *keys;
        unsigned short cache[2];
    };
    float *GetNeutralVector4();
    void AccumulateWeightedVector4(void *accum, void *sample, float *totalWeight, float weight);
    void *SampleVector4Track(void *out, unsigned int time, unsigned short *cache, void *entry);
    float AccumulateOverrideVector4(void *outQuat, void *layers, unsigned int count, void *tracks, unsigned int base);
};
// FUNCTION: 0x005448C0
float Animation::AccumulateOverrideVector4(void *outQuat, void *layers, unsigned int count, void *tracks,
                                           unsigned int base)
{
    Vec4 tmp;
    Vec4 sample = *(Vec4 *)GetNeutralVector4();
    float total = 0.0f;
    *(Vec4 *)outQuat = *(Vec4 *)GetNeutralVector4();
    if (count > 0)
    {
        float *p = (float *)((char *)layers + 0xc);
        unsigned int n = count;
        do
        {
            float weight = *p;
            unsigned int idx = *(unsigned short *)(p + 1);
            if (idx != 0xffffffff && weight > 0.0f)
            {
                Track *track = (Track *)tracks + idx + base;
                if (track->keys != 0)
                {
                    Vec4 *pv = (Vec4 *)track->keys->SampleVector4Track(&tmp, *(unsigned short *)((char *)p + 6),
                                                                       track->cache, p - 3);
                    sample = *pv;
                    AccumulateWeightedVector4(outQuat, &sample, &total, weight);
                }
            }
            p += 5;
            n = n - 1;
        } while (n != 0);
    }
    return total;
}
