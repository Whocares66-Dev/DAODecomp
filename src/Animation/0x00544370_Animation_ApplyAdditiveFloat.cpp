class Animation
{
  public:
    float *GetNeutralFloat();
    void AddScaledFloat(float *dest, float *src, float scale);
    float SampleFloatTrack(unsigned int time, unsigned short *cache, void *entry);
    void ApplyAdditiveFloat(void *out, void *entries, unsigned int count, void *tracks, unsigned int base);
};

// FUNCTION: 0x00544370
void Animation::ApplyAdditiveFloat(void *out, void *entries, unsigned int count, void *tracks, unsigned int base)
{
    float value = *GetNeutralFloat();
    if (count > 0)
    {
        unsigned short *e = (unsigned short *)((char *)entries + 0x10);
        entries = (void *)count;
        do
        {
            float scale = *(float *)(e - 2);
            if (scale > 0.0f)
            {
                unsigned int idx = (unsigned int)e[0] + base;
                unsigned int *slot = (unsigned int *)((char *)tracks + idx * 8);
                Animation *track = (Animation *)*slot;
                if (track != 0)
                {
                    value = track->SampleFloatTrack(e[1], (unsigned short *)((char *)slot + 4), (char *)e - 0x10);
                    this->AddScaledFloat((float *)out, &value, scale);
                }
            }
            e += 10;
            entries = (void *)((int)entries - 1);
        } while (entries != 0);
    }
}
