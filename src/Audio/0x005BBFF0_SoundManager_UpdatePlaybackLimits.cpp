#include "std/_Tree/const_iterator.h"
#include "EclipsePrivate/CContentRenderer.h"
#include <math.h>
#include <algorithm>

class SoundEventInstance;
namespace std {
template <>
class vector<SoundEventInstance*> : public _Vector_val<SoundEventInstance*, allocator<SoundEventInstance*> > {
public:
    typedef SoundEventInstance* T;
    typedef _Vector_iterator<T, allocator<T> > iterator;
    __forceinline iterator begin() { return iterator(_Myfirst, this); }
    __forceinline iterator end() { return iterator(_Mylast, this); }
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    static T s_default;
    __forceinline unsigned size() const { return _Myfirst == 0 ? 0 : (unsigned)(_Mylast-_Myfirst); }
    __forceinline T& ElementAt(unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
    __forceinline T* GetOrDefault(unsigned n) {
        if (_Myfirst != 0) {
            if (n < size()) return &ElementAt(n);
        }
        return &s_default;
    }
};
}


struct Vector3 { float x, y, z; Vector3() {} };
class SoundEventInstance {
public:
    char pad0[0x10];
    float maxDistance;
    int maxPlaybacks;
    char pad1[0xc0 - 0x18];
    unsigned char notWanted;
    char pad2[3];
    float listenerDistance;

    bool IsPlaying(bool arg);
    bool IsValid();
    Vector3 GetPosition();
    bool Stop(bool immediate);
    bool Start(volatile int startArg, bool cutsceneScale);
    static bool LessByDistance(SoundEventInstance* a, SoundEventInstance* b);
};

typedef std::vector<SoundEventInstance*> InstanceVec;

typedef std::map<std::wstring, void*> GroupMap;
struct GroupIter {
    GroupMap::const_iterator pos;
    bool valid;
};
template<class T> class WStringMap {
public:
    GroupMap map;
    int pad[7];
    T defaultValue;
    __forceinline bool Begin(GroupIter* it) {
        if (map.empty()) return false;
        it->pos = map.begin();
        it->valid = true;
        return true;
    }
    __forceinline const T& GetFoundValue(GroupIter* it) {
        return it->valid ? it->pos->second : defaultValue;
    }
    __forceinline bool Next(GroupIter* it) {
        if (!it->valid) return false;
        ++it->pos;
        if (it->pos == map.end()) return false;
        return it->valid;
    }
};


class SoundManager {
public:
    char pad0[0x90];
    EclipsePrivate::CContentRenderer* renderer;
    char pad1[0xb8 - 0x94];
    WStringMap<void*> maxPlaybackGroups;

    void UpdatePlaybackLimits();
};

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
    if (v->_Myfirst == 0)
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

    GroupIter it;
    if (maxPlaybackGroups.Begin(&it)) {
        do {
            InstanceVec* v = (InstanceVec*)maxPlaybackGroups.GetFoundValue(&it);
            UpdateGroup(v, (const float*)&lpos);
        } while (maxPlaybackGroups.Next(&it));
    }
}
