#include "Math/VectorUA4f.h"    // verified class header (tools/adopt.py)
#include "Animation/KeyTrack.h" // verified class header (tools/adopt.py)
namespace Math
{
struct Vector4f
{
    float x, y, z, w;
    void *Scaled(void *out, float s);
};

} // namespace Math

class AnimationSampler
{
  public:
    void *SampleVector4Track(void *out, unsigned int time, unsigned short *cache, void *entry);
};

struct Work
{
    Math::Vector4f b;
    Math::Vector4f a;
    Math::Vector4f tmp;
};

// FUNCTION: 0x00811B20
void *AnimationSampler::SampleVector4Track(void *out, unsigned int time, unsigned short *cache, void *entry)
{
    Math::Vector4f key0;
    Math::Vector4f key1;
    Work w;
    reinterpret_cast<Animation::KeyTrack *>(this)->FindKeyPair((unsigned int *)&key0, (float *)&key1, (float *)&cache,
                                                               time, cache);
    w.a.x = key0.x;
    w.a.y = key0.y;
    w.a.z = key0.z;
    w.a.w = key0.w;
    w.b.x = key1.x;
    w.b.y = key1.y;
    w.b.z = key1.z;
    w.b.w = key1.w;
    void *other = w.b.Scaled(&w.tmp, *(float *)&cache);
    reinterpret_cast<Math::VectorUA4f *>(w.a.Scaled(&w.b, 1.0f - *(float *)&cache))->Add(out, other);
    return out;
}
