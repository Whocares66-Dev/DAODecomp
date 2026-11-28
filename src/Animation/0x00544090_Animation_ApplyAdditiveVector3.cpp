#include <xmmintrin.h>

class Animation
{
  public:
    struct Entry
    {
        float value[3];
        float scale;
        unsigned short track;
        unsigned short time;
    };
    struct Track
    {
        Animation *keys;
        unsigned short cache[2];
    };
    void *SampleVector3Track(void *out, unsigned int time, unsigned short *cache, void *entry);
    float *GetNeutralVector3();
    void AddScaledVector3(void *dest, void *vec, float scale);
    void ApplyAdditiveVector3(void *out, void *entries, unsigned int count, void *tracks, unsigned int base);
};

struct Vec4
{
    __declspec(align(16)) float v[4];
};

// FUNCTION: 0x00544090
void Animation::ApplyAdditiveVector3(void *out, void *entries, unsigned int count, void *tracks, unsigned int base)
{
    Vec4 tmp;
    Vec4 cur;
    float *nv = GetNeutralVector3();
    cur.v[0] = nv[0];
    cur.v[1] = nv[1];
    cur.v[2] = nv[2];
    Entry *e = (Entry *)entries;
    for (unsigned int i = 0; i < count; i++)
    {
        float scale = e[i].scale;
        if (scale > 0.0f)
        {
            Animation **track = (Animation **)((char *)tracks + (e[i].track + base) * 8);
            Animation *k = *track;
            if (k != 0)
            {
                *(__m128 *)cur.v =
                    *(__m128 *)k->SampleVector3Track(&tmp, e[i].time, (unsigned short *)(track + 1), &e[i]);
                AddScaledVector3(out, &cur, scale);
            }
        }
    }
}
