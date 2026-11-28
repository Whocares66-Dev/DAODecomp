// Candidate for 0x005442B0 Animation::AccumulateOverrideFloat.

class Animation
{
  public:
    float *GetNeutralFloat();
    void AccumulateWeightedFloat(float *accum, float *value, float *totalWeight, float weight);
    float SampleFloatTrack(unsigned int time, unsigned short *cache, void *entry);

    float AccumulateOverrideFloat(float *out, void *entries, unsigned int count, void *tracks, unsigned int trackBase);
};

// FUNCTION: 0x005442B0
float Animation::AccumulateOverrideFloat(float *out, void *entries, unsigned int count, void *tracks,
                                         unsigned int trackBase)
{
    float sample = *GetNeutralFloat();
    float total = 0.0f;
    *out = *GetNeutralFloat();
    if (count > 0)
    {
        float *p = (float *)((char *)entries + 0xc);
        entries = (void *)count;
        do
        {
            float weight = *p;
            unsigned int idx = *(unsigned short *)(p + 1);
            if (idx != 0xffffffff && weight > 0.0f)
            {
                unsigned int *track = (unsigned int *)((char *)tracks + (idx + trackBase) * 8);
                Animation *keys = (Animation *)track[0];
                if (keys != 0)
                {
                    sample = keys->SampleFloatTrack(*(unsigned short *)((char *)p + 6), (unsigned short *)(track + 1),
                                                    p - 3);
                    AccumulateWeightedFloat(out, &sample, &total, weight);
                }
            }
            p += 5;
            entries = (void *)((char *)entries - 1);
        } while (entries != 0);
    }
    return total;
}
