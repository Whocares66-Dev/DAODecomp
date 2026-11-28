#include "Animation/ModelAnimationNode.h"

namespace
{
struct Quat;

class Animation
{
  public:
    float *GetNeutralRotation();
    void ComposeAdditiveRotation(void *dest, void *quat, float weight);

    void ApplyAdditiveRotation(Quat *out, void *entries, unsigned int count, void *tracks, unsigned int base);
};

struct Quat
{
    float x, y, z, w;
};

// stand-in body (0x00749BA0 trick): tells the compiler which registers the call
// clobbers
float *Animation::GetNeutralRotation()
{
    static float s_identity[4];
    return s_identity;
}

// FUNCTION: 0x00544620
void Animation::ApplyAdditiveRotation(Quat *out, void *entries, unsigned int count, void *tracks, unsigned int base)
{
    Animation *self = this;
    float *pfVar1 = GetNeutralRotation();
    Quat local_20;
    Quat local_10;
    local_20.x = pfVar1[0];
    local_20.y = pfVar1[1];
    local_20.z = pfVar1[2];
    local_20.w = pfVar1[3];
    if (count > 0)
    {
        unsigned short *puVar2 = (unsigned short *)((char *)entries + 0x10);
        entries = (void *)count;
        do
        {
            float weight = *(float *)(puVar2 - 2);
            if (weight > 0.0f)
            {
                unsigned int idx = puVar2[0] + base;
                unsigned int *track = (unsigned int *)((char *)tracks + idx * 8);
                ::Animation::ModelAnimationNode *node = (::Animation::ModelAnimationNode *)track[0];
                if (node)
                {
                    pfVar1 = (float *)node->SampleRotation(&local_10, puVar2[1], (unsigned short *)(track + 1),
                                                           (int)(puVar2 - 8));
                    local_20.x = pfVar1[0];
                    local_20.y = pfVar1[1];
                    local_20.z = pfVar1[2];
                    local_20.w = pfVar1[3];
                    self->ComposeAdditiveRotation(out, &local_20, weight);
                }
            }
            puVar2 = puVar2 + 10;
            entries = (void *)((char *)entries - 1);
        } while (entries != 0);
    }
}

} // namespace
