class Animation
{
  public:
    struct BlendNode
    {
        float value;
        int pad04[3];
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
    float SampleFloatTrack(unsigned int time, unsigned short *cache, void *entry);
    void AccumulateWeightedFloat(float *accum, float *value, float *totalWeight, float weight);

    void BlendTreeFloat(float *out, void *nodes, unsigned int count, void *tracks, unsigned int trackBase);

  private:
    float unk0;
};

// FUNCTION: 0x00544410
void Animation::BlendTreeFloat(float *out, void *nodes, unsigned int count, void *tracks, unsigned int trackBase)
{
    BlendNode *n = (BlendNode *)nodes;
    *out = unk0;
    float total = 0.0f;
    for (unsigned int i = 0; i < count; i++)
    {
        BlendNode *node = &n[i];
        if (node->childCount == 0)
        {
            Track *t = &((Track *)tracks)[node->track + trackBase];
            if (t->keys != 0)
                node->value = t->keys->SampleFloatTrack(node->time, t->cache, node->pad10);
            else
                node->value = unk0;
        }
        else
        {
            float accum = n[node->firstChild].value;
            total = n[node->firstChild].weight;
            for (unsigned int k = 1; k < node->childCount; k++)
            {
                float v = n[node->firstChild + k].value;
                AccumulateWeightedFloat(&accum, &v, &total, n[node->firstChild + k].weight);
            }
            node->value = accum;
        }
    }
    if (count > 0)
        *out = n[count - 1].value;
}
