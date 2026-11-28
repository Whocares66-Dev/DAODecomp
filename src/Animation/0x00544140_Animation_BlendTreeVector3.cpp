#include <xmmintrin.h>

__declspec(align(16)) struct Vec4
{
    float x, y, z, w;
    Vec4() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
};

__declspec(align(16)) struct RawVec
{
    float x, y, z, w;
};

class Animation
{
  public:
    struct BlendNode
    {
        RawVec value;
        int pad10[3];
        unsigned int firstChild;
        unsigned int childCount;
        float weight;
        unsigned short track;
        unsigned short time;
        int pad2C;
    };
    struct Track
    {
        Animation *keys;
        unsigned short cache[2];
    };
    void *SampleVector3Track(void *out, unsigned int time, unsigned short *cache, void *entry);
    void AccumulateWeightedVector3(void *accum, void *sample, float *totalWeight, float weight);

    void BlendTreeVector3(void *out, void *nodes, unsigned int count, void *tracks, unsigned int base);

  private:
    RawVec unk0;
};

// FUNCTION: 0x00544140
void Animation::BlendTreeVector3(void *out, void *nodes, unsigned int count, void *tracks, unsigned int base)
{
    BlendNode *n = (BlendNode *)nodes;
    Vec4 accum;
    Vec4 v;
    float total = 0.0f;
    *(__m128 *)out = *(__m128 *)&unk0;
    for (unsigned int i = 0; i < count; i++)
    {
        BlendNode *node = &n[i];
        if (node->childCount == 0)
        {
            Track *t = &((Track *)tracks)[node->track + base];
            RawVec tmp;
            if (t->keys != 0)
                *(__m128 *)&node->value =
                    *(__m128 *)t->keys->SampleVector3Track(&tmp, node->time, t->cache, node->pad10);
            else
                *(__m128 *)&node->value = *(__m128 *)&unk0;
        }
        else
        {
            *(__m128 *)&accum = *(__m128 *)&n[node->firstChild].value;
            total = n[node->firstChild].weight;
            for (unsigned int k = 1; k < node->childCount; k++)
            {
                *(__m128 *)&v = *(__m128 *)&n[node->firstChild + k].value;
                AccumulateWeightedVector3(&accum, &v, &total, n[node->firstChild + k].weight);
            }
            *(__m128 *)&node->value = *(__m128 *)&accum;
        }
    }
    if (count > 0)
        *(__m128 *)out = *(__m128 *)&n[count - 1].value;
}
