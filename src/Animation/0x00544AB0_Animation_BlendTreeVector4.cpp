struct Vec4
{
    float x, y, z, w;
    Vec4() : x(0), y(0), z(0), w(0)
    {
    }
};
struct RawVec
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
        unsigned int firstChild, childCount;
        float weight;
        unsigned short track, time;
        int pad2C;
    };
    struct Track
    {
        Animation *keys;
        unsigned short cache[2];
    };
    void *SampleVector4Track(void *out, unsigned int time, unsigned short *cache, void *entry);
    void AccumulateWeightedVector4(void *accum, void *sample, float *totalWeight, float weight);
    void BlendTreeVector4(void *out, void *nodes, unsigned int count, void *tracks, unsigned int base);
    RawVec unk0;
};
// FUNCTION: 0x00544AB0
void Animation::BlendTreeVector4(void *out, void *nodes, unsigned int count, void *tracks, unsigned int base)
{
    BlendNode *n = (BlendNode *)nodes;
    Vec4 accum;
    Vec4 v;
    float total = 0.0f;
    *(RawVec *)out = unk0;
    for (unsigned int i = 0; i < count; i++)
    {
        BlendNode *node = &n[i];
        if (node->childCount == 0)
        {
            Track *t = &((Track *)tracks)[node->track + base];
            RawVec tmp;
            if (t->keys != 0)
                node->value = *(RawVec *)t->keys->SampleVector4Track(&tmp, node->time, t->cache, node->pad10);
            else
                node->value = unk0;
        }
        else
        {
            *(RawVec *)&accum = n[node->firstChild].value;
            total = n[node->firstChild].weight;
            for (unsigned int k = 1; k < node->childCount; k++)
            {
                *(RawVec *)&v = n[node->firstChild + k].value;
                AccumulateWeightedVector4(&accum, &v, &total, n[node->firstChild + k].weight);
            }
            node->value = *(RawVec *)&accum;
        }
    }
    if (count > 0)
        *(RawVec *)out = n[count - 1].value;
}
