#include "PCH/AnimationPCH.h"
#include "Animation/KeyTrack.h"
#include "Animation/ModelAnimationNode.h"
#include "Math/Float4.h"
#include <xmmintrin.h>

typedef Animation::Animation AnimationController;

namespace
{
// Local views of the controller arrays the blend routines walk.
struct PlainVec4
{
    float x, y, z, w;
};

struct ZeroPlainVec4
{
    float x, y, z, w;
    ZeroPlainVec4() : x(0), y(0), z(0), w(0)
    {
    }
};

__declspec(align(16)) struct RawVec
{
    float x, y, z, w;
};

__declspec(align(16)) struct ZeroVec4
{
    float x, y, z, w;
    ZeroVec4() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
};

struct AlignedVec4
{
    __declspec(align(16)) float v[4];
};

struct TrackEntry
{
    float value[3];
    float scale;
    unsigned short track;
    unsigned short time;
};

struct TrackSlot
{
    AnimationController *keys;
    unsigned short cache[2];
};

struct VecBlendNode
{
    RawVec value;
    int scale[3];
    unsigned int firstChild;
    unsigned int childCount;
    float weight;
    unsigned short track;
    unsigned short time;
    int pad2C;
};

struct Vec4BlendNode
{
    PlainVec4 value;
    int scale[3];
    unsigned int firstChild, childCount;
    float weight;
    unsigned short track, time;
    int pad2C;
};

struct FloatBlendNode
{
    float value;
    int pad04[3];
    int scale[3];
    unsigned int firstChild;
    unsigned int childCount;
    float weight;
    unsigned short track;
    unsigned short time;
    int pad2C;
};

} // namespace

// From src/Animation/0x00543FC0_Animation_AccumulateOverrideVector3.cpp
// FUNCTION: 0x00543FC0
float AnimationController::AccumulateOverrideVector3(void *out, void *entries, unsigned int count, void *tracks,
                                                     unsigned int base)
{
    PlainVec4 sample;
    float total;
    PlainVec4 scratch;
    float *n = GetNeutralVector3();
    sample.x = n[0];
    sample.y = n[1];
    sample.z = n[2];
    total = 0.0f;
    *(__m128 *)out = *(__m128 *)GetNeutralVector3();
    if (count > 0)
    {
        float *p = (float *)((char *)entries + 0xc);
        unsigned int remaining = count;
        do
        {
            float weight = *p;
            int idx = *(unsigned short *)(p + 1);
            if (idx != -1 && weight > 0.0f)
            {
                unsigned int *track = (unsigned int *)((char *)tracks + (idx + base) * 8);
                AnimationController *keys = (AnimationController *)track[0];
                if (keys != 0)
                {
                    *(__m128 *)&sample = *(__m128 *)keys->SampleVector3Track(&scratch, ((TrackEntry *)(p - 3))->time,
                                                                             (unsigned short *)(track + 1), p - 3);
                    AccumulateWeightedVector3(out, &sample, &total, weight);
                }
            }
            p += 5;
            remaining--;
        } while (remaining != 0);
    }
    return total;
}

// From src/Animation/0x00544090_Animation_ApplyAdditiveVector3.cpp
// FUNCTION: 0x00544090
void AnimationController::ApplyAdditiveVector3(void *out, void *entries, unsigned int count, void *tracks,
                                               unsigned int base)
{
    AlignedVec4 tmp;
    AlignedVec4 cur;
    float *nv = GetNeutralVector3();
    cur.v[0] = nv[0];
    cur.v[1] = nv[1];
    cur.v[2] = nv[2];
    TrackEntry *e = (TrackEntry *)entries;
    for (unsigned int i = 0; i < count; i++)
    {
        float scale = e[i].scale;
        if (scale > 0.0f)
        {
            AnimationController **track = (AnimationController **)((char *)tracks + (e[i].track + base) * 8);
            AnimationController *k = *track;
            if (k != 0)
            {
                *(__m128 *)cur.v =
                    *(__m128 *)k->SampleVector3Track(&tmp, e[i].time, (unsigned short *)(track + 1), &e[i]);
                AddScaledVector3(out, &cur, scale);
            }
        }
    }
}

// From src/Animation/0x00544140_Animation_BlendTreeVector3.cpp
// FUNCTION: 0x00544140
void AnimationController::BlendTreeVector3(void *out, void *nodes, unsigned int count, void *tracks, unsigned int base)
{
    VecBlendNode *n = (VecBlendNode *)nodes;
    ZeroVec4 accum;
    ZeroVec4 v;
    float total = 0.0f;
    *(__m128 *)out = *(__m128 *)neutral;
    for (unsigned int i = 0; i < count; i++)
    {
        VecBlendNode *node = &n[i];
        if (node->childCount == 0)
        {
            TrackSlot *t = &((TrackSlot *)tracks)[node->track + base];
            RawVec tmp;
            if (t->keys != 0)
                *(__m128 *)&node->value =
                    *(__m128 *)t->keys->SampleVector3Track(&tmp, node->time, t->cache, node->scale);
            else
                *(__m128 *)&node->value = *(__m128 *)neutral;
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

// FUNCTION: 0x00544270
bool AnimationController::AnyTrackHasKey(void *base, unsigned int count, int stride, int start)
{
    bool result = false;
    unsigned int i = 0;
    if (0 < count)
    {
        int step = stride * 8;
        char *p = (char *)base + start * 8;
        do
        {
            if (*(int *)p != 0)
            {
                result = true;
                break;
            }
            ++i;
            p += step;
        } while (i < count);
    }
    return result;
}

// From src/Animation/0x005442B0_Animation_AccumulateOverrideFloat.cpp
// FUNCTION: 0x005442B0
float AnimationController::AccumulateOverrideFloat(float *out, void *entries, unsigned int count, void *tracks,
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
                AnimationController *keys = (AnimationController *)track[0];
                if (keys != 0)
                {
                    sample =
                        keys->SampleFloatTrack(((TrackEntry *)(p - 3))->time, (unsigned short *)(track + 1), p - 3);
                    AccumulateWeightedFloat(out, &sample, &total, weight);
                }
            }
            p += 5;
            entries = (void *)((char *)entries - 1);
        } while (entries != 0);
    }
    return total;
}

// From src/Animation/0x00544370_Animation_ApplyAdditiveFloat.cpp
// FUNCTION: 0x00544370
void AnimationController::ApplyAdditiveFloat(void *out, void *entries, unsigned int count, void *tracks,
                                             unsigned int base)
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
                AnimationController *track = (AnimationController *)*slot;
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

// From src/Animation/0x00544410_Animation_BlendTreeFloat.cpp
// FUNCTION: 0x00544410
void AnimationController::BlendTreeFloat(float *out, void *nodes, unsigned int count, void *tracks,
                                         unsigned int trackBase)
{
    FloatBlendNode *n = (FloatBlendNode *)nodes;
    *out = neutral[0];
    float total = 0.0f;
    for (unsigned int i = 0; i < count; i++)
    {
        FloatBlendNode *node = &n[i];
        if (node->childCount == 0)
        {
            TrackSlot *t = &((TrackSlot *)tracks)[node->track + trackBase];
            if (t->keys != 0)
                node->value = t->keys->SampleFloatTrack(node->time, t->cache, node->scale);
            else
                node->value = neutral[0];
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

// FUNCTION: 0x00544510
float AnimationController::BlendRotations(void *outValue, void *entries, unsigned int count, void *tracks,
                                          unsigned int trackBase)
{
    float *out = (float *)outValue;
    float total;
    PlainVec4 sample;
    PlainVec4 buf;
    float *n = GetNeutralRotation();
    sample.x = n[0];
    sample.y = n[1];
    sample.z = n[2];
    sample.w = n[3];
    total = 0.0f;
    n = GetNeutralRotation();
    out[0] = n[0];
    out[1] = n[1];
    out[2] = n[2];
    out[3] = n[3];
    if (count > 0)
    {
        float *p = (float *)((char *)entries + 0xc);
        unsigned int remaining = count;
        do
        {
            float weight = *p;
            unsigned int idx = *(unsigned short *)(p + 1);
            if (idx != 0xffffffff && weight > 0.0f)
            {
                unsigned int *track = (unsigned int *)((char *)tracks + (idx + trackBase) * 8);
                ::Animation::ModelAnimationNode *keys = (::Animation::ModelAnimationNode *)track[0];
                if (keys != 0)
                {
                    float *s = (float *)keys->SampleRotation((void *)&buf, ((TrackEntry *)(p - 3))->time,
                                                             (unsigned short *)(track + 1), (const void *)(p - 3));
                    sample.x = s[0];
                    sample.y = s[1];
                    sample.z = s[2];
                    sample.w = s[3];
                    AccumulateWeightedRotation(out, &sample, &total, weight);
                }
            }
            p += 5;
            remaining = remaining - 1;
        } while (remaining != 0);
    }
    return total;
}

// FUNCTION: 0x00544620
void AnimationController::ApplyAdditiveRotation(void *output, void *entries, unsigned int count, void *tracks,
                                                unsigned int base)
{
    float *n = GetNeutralRotation();
    PlainVec4 sample;
    PlainVec4 buf;
    sample.x = n[0];
    sample.y = n[1];
    sample.z = n[2];
    sample.w = n[3];
    if (count > 0)
    {
        unsigned short *e = (unsigned short *)((char *)entries + 0x10);
        entries = (void *)count;
        do
        {
            float weight = *(float *)(e - 2);
            if (weight > 0.0f)
            {
                unsigned int idx = e[0] + base;
                unsigned int *track = (unsigned int *)((char *)tracks + idx * 8);
                ::Animation::ModelAnimationNode *node = (::Animation::ModelAnimationNode *)track[0];
                if (node)
                {
                    n = (float *)node->SampleRotation(&buf, e[1], (unsigned short *)(track + 1), (const void *)(e - 8));
                    sample.x = n[0];
                    sample.y = n[1];
                    sample.z = n[2];
                    sample.w = n[3];
                    ComposeAdditiveRotation(output, &sample, weight);
                }
            }
            e = e + 10;
            entries = (void *)((char *)entries - 1);
        } while (entries != 0);
    }
}

// From src/Animation/0x005448C0_Animation_AccumulateOverrideVector4.cpp
// FUNCTION: 0x005448C0
float AnimationController::AccumulateOverrideVector4(void *outQuat, void *layers, unsigned int count, void *tracks,
                                                     unsigned int base)
{
    PlainVec4 tmp;
    PlainVec4 sample = *(PlainVec4 *)GetNeutralVector4();
    float total = 0.0f;
    *(PlainVec4 *)outQuat = *(PlainVec4 *)GetNeutralVector4();
    if (count > 0)
    {
        float *p = (float *)((char *)layers + 0xc);
        unsigned int n = count;
        do
        {
            float weight = *p;
            unsigned int idx = *(unsigned short *)(p + 1);
            if (idx != 0xffffffff && weight > 0.0f)
            {
                TrackSlot *track = (TrackSlot *)tracks + idx + base;
                if (track->keys != 0)
                {
                    PlainVec4 *pv = (PlainVec4 *)track->keys->SampleVector4Track(&tmp, ((TrackEntry *)(p - 3))->time,
                                                                                 track->cache, p - 3);
                    sample = *pv;
                    AccumulateWeightedVector4(outQuat, &sample, &total, weight);
                }
            }
            p += 5;
            n = n - 1;
        } while (n != 0);
    }
    return total;
}

// From src/Animation/0x005449D0_Animation_ApplyAdditiveVector4.cpp
// FUNCTION: 0x005449D0
void AnimationController::ApplyAdditiveVector4(void *out, void *entries, unsigned int count, void *tracks,
                                               unsigned int base)
{
    PlainVec4 value = *(PlainVec4 *)GetNeutralVector4();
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
                AnimationController *track = (AnimationController *)*slot;
                if (track != 0)
                {
                    value = *(PlainVec4 *)track->SampleVector4Track(temp, e[1], (unsigned short *)((char *)slot + 4),
                                                                    (char *)e - 0x10);
                    this->AddScaledVector4(out, &value, scale);
                }
            }
            e += 10;
            entries = (void *)((int)entries - 1);
        } while (entries != 0);
    }
}

// From src/Animation/0x00544AB0_Animation_BlendTreeVector4.cpp
// FUNCTION: 0x00544AB0
void AnimationController::BlendTreeVector4(void *out, void *nodes, unsigned int count, void *tracks, unsigned int base)
{
    Vec4BlendNode *n = (Vec4BlendNode *)nodes;
    ZeroPlainVec4 accum;
    ZeroPlainVec4 v;
    float total = 0.0f;
    *(PlainVec4 *)out = *(PlainVec4 *)neutral;
    for (unsigned int i = 0; i < count; i++)
    {
        Vec4BlendNode *node = &n[i];
        if (node->childCount == 0)
        {
            TrackSlot *t = &((TrackSlot *)tracks)[node->track + base];
            PlainVec4 tmp;
            if (t->keys != 0)
                node->value = *(PlainVec4 *)t->keys->SampleVector4Track(&tmp, node->time, t->cache, node->scale);
            else
                node->value = *(PlainVec4 *)neutral;
        }
        else
        {
            *(PlainVec4 *)&accum = n[node->firstChild].value;
            total = n[node->firstChild].weight;
            for (unsigned int k = 1; k < node->childCount; k++)
            {
                *(PlainVec4 *)&v = n[node->firstChild + k].value;
                AccumulateWeightedVector4(&accum, &v, &total, n[node->firstChild + k].weight);
            }
            node->value = *(PlainVec4 *)&accum;
        }
    }
    if (count > 0)
        *(PlainVec4 *)out = n[count - 1].value;
}

// From src/Animation/0x00544E20_Animation_UpdateVectorController.cpp
// FUNCTION: 0x00544E20
void AnimationController::UpdateVectorController(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5,
                                                 unsigned int p6, void *p7, unsigned int p8, int p9, int p10,
                                                 unsigned int p11)
{
    RawVec a;
    RawVec b;
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1)
    {
        float *n = GetNeutralVector3();
        a.x = n[0];
        a.y = n[1];
        a.z = n[2];
        n = GetNeutralVector3();
        b.x = n[0];
        b.y = n[1];
        b.z = n[2];
        float w = AccumulateOverrideVector3(&a, p3, p4, p7, p11);
        if (w < 1.0f)
        {
            BlendTreeVector3(&b, p1, p2, p7, p11);
            if (w > 0.0f)
            {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedVector3(&b, &a, &total, weight);
            }
        }
        else
        {
            *(__m128 *)&b = *(__m128 *)&a;
        }
        ApplyAdditiveVector3(&b, p5, p6, p7, p11);
        *(__m128 *)output = *(__m128 *)&b;
    }
}

// From src/Animation/0x00544F30_Animation_UpdateFloatController.cpp
// FUNCTION: 0x00544F30
void AnimationController::UpdateFloatController(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5,
                                                unsigned int p6, void *p7, unsigned int p8, int p9, int p10,
                                                unsigned int p11)
{
    float a;
    float b;
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1)
    {
        a = *GetNeutralFloat();
        b = *GetNeutralFloat();
        float w = AccumulateOverrideFloat(&a, p3, p4, p7, p11);
        if (w < 1.0f)
        {
            BlendTreeFloat(&b, p1, p2, p7, p11);
            if (w > 0.0f)
            {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedFloat(&b, &a, &total, weight);
            }
        }
        else
        {
            b = a;
        }
        ApplyAdditiveFloat(&b, p5, p6, p7, p11);
        *(float *)output = b;
    }
}

// FUNCTION: 0x00545020
void AnimationController::UpdateRotationController(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5,
                                                   unsigned int p6, void *p7, unsigned int p8, int p9, int p10,
                                                   unsigned int p11)
{
    Math::Float4 a;
    Math::Float4 b;
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1)
    {
        float *n = GetNeutralRotation();
        a.x = n[0];
        a.y = n[1];
        a.z = n[2];
        a.w = n[3];
        n = GetNeutralRotation();
        b.x = n[0];
        b.y = n[1];
        b.z = n[2];
        b.w = n[3];
        float w = BlendRotations(&a, p3, p4, p7, p11);
        if (w < 1.0f)
        {
            BlendTreeRotation(&b, p1, p2, p7, p11);
            if (w > 0.0f)
            {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedRotation(&b, &a, &total, weight);
            }
        }
        else
        {
            b.x = a.x;
            b.y = a.y;
            b.z = a.z;
            b.w = a.w;
        }
        ApplyAdditiveRotation(&b, p5, p6, p7, p11);
        Math::Float4 *o = static_cast<Math::Float4 *>(output);
        o->x = b.x;
        o->y = b.y;
        o->z = b.z;
        o->w = b.w;
    }
}

// FUNCTION: 0x00545170
void AnimationController::UpdateVector4Controller(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5,
                                                  unsigned int p6, void *p7, unsigned int p8, int p9, int p10,
                                                  unsigned int p11)
{
    unsigned int b[4];
    unsigned int a[4];
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1)
    {
        unsigned int *n = reinterpret_cast<unsigned int *>(GetNeutralVector4());
        a[0] = n[0];
        a[1] = n[1];
        a[2] = n[2];
        a[3] = n[3];
        n = reinterpret_cast<unsigned int *>(GetNeutralVector4());
        b[0] = n[0];
        b[1] = n[1];
        b[2] = n[2];
        b[3] = n[3];
        float w = AccumulateOverrideVector4(&a, p3, p4, p7, p11);
        if (w < 1.0f)
        {
            BlendTreeVector4(&b, p1, p2, p7, p11);
            if (w > 0.0f)
            {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedVector4(&b, &a, &total, weight);
            }
        }
        else
        {
            b[0] = a[0];
            b[1] = a[1];
            b[2] = a[2];
            b[3] = a[3];
        }
        ApplyAdditiveVector4(&b, p5, p6, p7, p11);
        unsigned int *o = static_cast<unsigned int *>(output);
        o[0] = b[0];
        o[1] = b[1];
        o[2] = b[2];
        o[3] = b[3];
    }
}
