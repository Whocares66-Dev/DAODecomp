#include "Animation/KeyTrack.h"  // verified class header (tools/adopt.py)
#include <xmmintrin.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

class AnimationFloatTrack {
public:
    float SampleFloatTrack(unsigned int time, unsigned short* cache, void* entry);
};

// The sampler uses a KeyTrack as its implicit this argument.
class AnimationVector3TrackSampler {
public:
    void* SampleVector3Track(void* out, unsigned int time, unsigned short* cache, void* entry);
};

struct Vec3f {
    float x, y, z;
};

__declspec(align(16)) struct Vec4a {
    float x, y, z, w;
};

namespace Math {
struct Vector4f {
    float x, y, z, w;
    void* Scaled(void* out, float s);
};

}

class AnimationSampler {
public:
    void* SampleVector4Track(void* out, unsigned int time, unsigned short* cache, void* entry);
};

struct Work {
    Math::Vector4f b;
    Math::Vector4f a;
    Math::Vector4f tmp;
};

// From src/Animation/0x00811330_Animation_SampleFloatTrack.cpp
// FUNCTION: 0x00811330
float AnimationFloatTrack::SampleFloatTrack(unsigned int time, unsigned short* cache, void* entry)
{
    float local;
    reinterpret_cast<Animation::KeyTrack*>(this)->FindKeyPair((unsigned int*)&time, &local, (float*)&cache, time, cache);
    float x = *(float*)&cache;
    float t = *(float*)&time;
    return (1.0f - x) * t + local * x;
}

// From src/Animation/0x00811A60_Animation_SampleVector3Track.cpp
// FUNCTION: 0x00811A60
void* AnimationVector3TrackSampler::SampleVector3Track(void* out, unsigned int time, unsigned short* cache, void* entry)
{
    Vec4a key0;
    Vec4a key1;
    float blend;
    Animation::KeyTrack* track = (Animation::KeyTrack*)this;
    track->FindKeyPair(&key0, &key1, &blend, (unsigned short)time, cache);
    Vec3f* o = (Vec3f*)out;
    const Vec3f* e = (const Vec3f*)entry;
    o->x = key0.x;
    o->y = key0.y;
    o->z = key0.z;
    Vec4a t1;
    Vec4a t2;
    t1.x = blend * key1.x;
    t1.y = blend * key1.y;
    t1.z = blend * key1.z;
    float nb = 1.0f - blend;
    t2.x = nb * key0.x;
    t2.y = nb * key0.y;
    t2.z = nb * key0.z;
    *(__m128*)out = _mm_add_ps(*(__m128*)&t2, *(__m128*)&t1);
    double oldx = o->x;
    o->x = e->x;
    o->x *= oldx;
    o->y = e->y * o->y;
    o->z = e->z * o->z;
    return out;
}

// From src/Animation/0x00811B20_Animation_SampleVector4Track.cpp
// FUNCTION: 0x00811B20
void* AnimationSampler::SampleVector4Track(void* out, unsigned int time, unsigned short* cache, void* entry)
{
    Math::Vector4f key0;
    Math::Vector4f key1;
    Work w;
    reinterpret_cast<Animation::KeyTrack*>(this)->FindKeyPair((unsigned int*)&key0, (float*)&key1, (float*)&cache, time, cache);
    w.a.x = key0.x;
    w.a.y = key0.y;
    w.a.z = key0.z;
    w.a.w = key0.w;
    w.b.x = key1.x;
    w.b.y = key1.y;
    w.b.z = key1.z;
    w.b.w = key1.w;
    void* other = w.b.Scaled(&w.tmp, *(float*)&cache);
    reinterpret_cast<Math::VectorUA4f*>(w.a.Scaled(&w.b, 1.0f - *(float*)&cache))->Add(out, other);
    return out;
}
