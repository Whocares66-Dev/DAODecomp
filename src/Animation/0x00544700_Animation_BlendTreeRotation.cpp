// Candidate for 0x00544700 Animation::BlendTreeRotation.

#include "Animation/ModelAnimationNode.h" // verified class header (tools/adopt.py)
struct Quat
{
    float x, y, z, w;
};

__forceinline void CopyQuat(Quat *d, const Quat *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

struct BlendLayer
{
    Quat rot;           // 0x00
    int pad10[3];       // 0x10
    int firstIndex;     // 0x1c
    unsigned int count; // 0x20
    float weight;       // 0x24
    unsigned short track, time;
    int unk2C;
};

namespace Animation
{
class Animation
{
  public:
    void AccumulateWeightedRotation(Quat *accum, Quat *sample, float *totalWeight, float weight);
    void BlendTreeRotation(Quat *out, void *entries, unsigned int count, void *tracks, unsigned int base);

  private:
    Quat restRotation; // +0x00
    int pad1[3];
    Quat *outVector; // +0x10
};

} // namespace Animation

// FUNCTION: 0x00544700
void Animation::Animation::BlendTreeRotation(Quat *out, void *entries, unsigned int count, void *tracks,
                                             unsigned int base)
{
    Quat sample;
    Quat accum;
    float total;
    CopyQuat(out, &restRotation);
    accum.x = 0.0f;
    accum.y = 0.0f;
    accum.z = 0.0f;
    accum.w = 1.0f;
    sample.x = 0.0f;
    sample.y = 0.0f;
    sample.z = 0.0f;
    sample.w = 1.0f;
    total = 0.0f;
    {
        char *node = (char *)entries;
        BlendLayer *pvVar3 = (BlendLayer *)entries;
        for (unsigned int i = 0; i < count; ++i)
        {
            if (*(unsigned int *)(node + 0x20) == 0)
            {
                int *piVar1 = (int *)((int)tracks + (*(unsigned short *)((char *)node + 0x28) + base) * 8);
                if (*piVar1 != 0)
                {
                    Quat tmp;
                    Quat *p = (Quat *)((::Animation::ModelAnimationNode *)*piVar1)
                                  ->SampleRotation(&tmp, *(unsigned short *)((char *)node + 0x2a),
                                                   (unsigned short *)(piVar1 + 1), (int)((char *)node + 0x10));
                    CopyQuat((Quat *)node, p);
                }
                else
                {
                    CopyQuat((Quat *)node, &restRotation);
                }
            }
            else
            {
                BlendLayer *first = (BlendLayer *)((char *)pvVar3 + *(int *)(node + 0x1c) * 0x30);
                CopyQuat(&accum, &first->rot);
                total = first->weight;
                unsigned int j = 1;
                if (1 < *(unsigned int *)(node + 0x20))
                {
                    do
                    {
                        CopyQuat(&sample, &pvVar3[*(int *)(node + 0x1c) + j].rot);
                        AccumulateWeightedRotation(&accum, &sample, &total, pvVar3[*(int *)(node + 0x1c) + j].weight);
                        j = j + 1;
                    } while (j < *(unsigned int *)(node + 0x20));
                }
                CopyQuat((Quat *)node, &accum);
            }
            node = node + 0x30;
        }
    }
    if (count > 0)
    {
        BlendLayer *last = (BlendLayer *)entries + count - 1;
        CopyQuat(out, &last->rot);
    }
}
