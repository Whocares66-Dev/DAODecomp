#include <vector>
#include "Math/Vector3.h"
#include "SoundEventInstance.h"
#include "WStringMap.h"
#include "SoundManager.h"
#include <map>
#include <string>
#include "EclipsePrivate/CContentRenderer.h"
#include <math.h>
#include <algorithm>

class SoundEventInstance;




typedef ECBase::ECDynArray<SoundEventInstance*> InstanceVec;




static __forceinline SoundEventInstance* At(InstanceVec* v, unsigned i)
{
    return *v->GetOrDefault(i);
}

static __forceinline unsigned Size(InstanceVec* v)
{
    return v->size();
}

static __forceinline float Dot3(const float* d)
{
    return (d[1] * d[1] + d[0] * d[0]) + d[2] * d[2];
}

static __forceinline float Sqrt(float x)
{
    return (float)sqrt((double)x);
}

static __forceinline float Length(const float* d)
{
    return Sqrt(Dot3(d));
}

static __forceinline void MeasureGroup(InstanceVec* v, const float* listener, int& maxPlay, unsigned n)
{
    unsigned i = 0;
    __declspec(align(16)) float d[4];
    volatile float len;
    if (n > 0) {
        do {
            SoundEventInstance* p = At(v, i);
            __declspec(align(16)) Vector3 pos = p->GetPosition();
            *(__m128*)d = _mm_sub_ps(*(__m128*)&pos, *(const __m128*)listener);
            len = Length(d);
            p->listenerDistance = len;
            if (p->maxPlaybacks > 0)
                maxPlay = p->maxPlaybacks;
            i++;
        } while (i < n);
    }
}

static __forceinline void UpdateGroup(InstanceVec* v, const float* listener)
{
    int maxPlay = 0;
    union { unsigned n; float cutoff; };
    if (v->RawFirst() == 0)
        (volatile unsigned&)n = 0;
    else
        (volatile unsigned&)n = v->size();
    MeasureGroup(v, listener, maxPlay, n);
    std::sort(v->begin(), v->end(), SoundEventInstance::LessByDistance);

    cutoff = 0.0f;
    int sz = (int)Size(v);
    if (sz >= maxPlay && maxPlay > 0) {
        cutoff = At(v, maxPlay - 1)->listenerDistance;
    }
    for (int k = (int)Size(v) - 1; k >= 0; --k) {
        SoundEventInstance* p = At(v, k);
        bool stop = false;
        if (k < maxPlay) {
            if (!p->IsPlaying(0)) {
                if (p->notWanted == 0 && p->listenerDistance < p->maxDistance * 1.100000023841858 + 2.0) {
                    p->Start(0, false);
                    p->notWanted = 0;
                }
                continue;
            } else {
                if (!(p->listenerDistance < 0.0f)) continue;
                if (p->notWanted != 0) continue;
                stop = true;
            }
        } else {
            float diff = p->listenerDistance - cutoff;
            if (p->notWanted == 0 && diff > 0.5f && p->IsValid())
                stop = true;
            else
                continue;
        }
        if (stop) {
            p->Stop(0);
            p->notWanted = 0;
        }
    }
}

// FUNCTION: 0x005BBFF0
void SoundManager::UpdatePlaybackLimits()
{
    __declspec(align(16)) struct {
        float x, y, z, w;
    } lpos;
    const float* rp = &renderer->listenerPosition.x;
    lpos.x = rp[0];
    lpos.y = rp[1];
    lpos.z = rp[2];

    WStringMap<InstanceVec*>::Iterator it;
    maxPlaybackGroups.Begin(it);
    if (it.valid) {
        do {
            InstanceVec* v = maxPlaybackGroups.Value(it);
            UpdateGroup(v, (const float*)&lpos);
            maxPlaybackGroups.Next(it);
        } while (it.valid);
    }
}
