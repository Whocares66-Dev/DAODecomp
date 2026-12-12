// The original translation unit of the object 0x00818490..0x00818680.

#include "PCH/AnimationPCH.h"
#include "Animation/ModelAnimationNode.h"
#include <string.h>

static inline float FastRecip(float x)
{
    float rc;
    _mm_store_ss(&rc, _mm_rcp_ss(_mm_load_ss(&x)));
    rc = (float)(rc * (2.0 - rc * x));
    return rc;
}

// FUNCTION: 0x00818490
void Animation::KeyTrack::FindKeyPair(void *key0, void *key1, float *blend, unsigned short time, unsigned short *cache)
{
    unsigned short idx = *cache;
    const unsigned short *current = Key(idx);
    const unsigned short *previous = Key((idx + 1) % (unsigned int)count);
    int delta = time - *current;
    if ((0x7fff < abs(delta)) ^ (delta < 0))
    {
        if (time > *current)
        {
            idx = (unsigned short)(count - 1);
            previous = current;
            current = Key(idx);
        }
        while (idx > 0 && *current > time)
        {
            --idx;
            previous = current;
            current = Key(idx);
        }
    }
    else
    {
        if (time < *current)
        {
            previous = current;
            current = Key(0);
            idx = 0;
        }
        while ((idx + 1) < count && *current < time)
        {
            ++idx;
            previous = current;
            current = Key(idx);
        }
    }
    float fraction = (time - *previous) * FastRecip(static_cast<float>(*current - *previous));
    memcpy(key0, previous + 1, stride - 2);
    memcpy(key1, current + 1, stride - 2);
    *blend = fraction;
    *cache = idx;
}

// FUNCTION: 0x00818630
Animation::KeyTrack *Animation::ModelAnimationNode::GetKeys()
{
    return &keyTrack;
}

// From
// src/Animation/0x00818640_Animation_ModelAnimationNode_GetMemoryFootprint.cpp
// FUNCTION: 0x00818640
void Animation::ModelAnimationNode::GetMemoryFootprint(int *bytes, int *other)
{
    *bytes = 0;
    *other = 0;
    *bytes = *bytes + 0x20;
    *bytes = *bytes + wcslen(name) * 2;
}
