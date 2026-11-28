class Animation
{
  public:
    struct Vec4f
    {
        float x, y, z, w;
    };
    float *GetNeutralVector4();
    void AddScaledVector4(void *dest, void *vec, float scale);
    void *SampleVector4Track(void *out, unsigned int time, unsigned short *cache, void *entry);
    void ApplyAdditiveVector4(void *out, void *entries, unsigned int count, void *tracks, unsigned int base);
};
// FUNCTION: 0x005449D0
void Animation::ApplyAdditiveVector4(void *out, void *entries, unsigned int count, void *tracks, unsigned int base)
{
    Vec4f value = *(Vec4f *)GetNeutralVector4();
    int temp[4];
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
                    value = *(Vec4f *)track->SampleVector4Track(temp, e[1], (unsigned short *)((char *)slot + 4),
                                                                (char *)e - 0x10);
                    this->AddScaledVector4(out, &value, scale);
                }
            }
            e += 10;
            entries = (void *)((int)entries - 1);
        } while (entries != 0);
    }
}
