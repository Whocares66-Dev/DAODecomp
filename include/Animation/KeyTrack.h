#pragma once

#include <string.h>
#include <stdlib.h>
#include <xmmintrin.h>

struct Vector3f;
class Quaternion;
namespace Math
{
class PointUA4f;
}

namespace Animation
{
// A node's key array (ModelAnimationNode +0x10, returned by GetKeys 0x00818630); the address library names
// FindKeyPair 0x00818490 Animation::KeyTrack::FindKeyPair.
class KeyTrack
{
  public:
    int count;           // +0
    float duration;      // +4, in seconds
    unsigned char *data; // +8
    unsigned int stride; // +0xc
    __forceinline unsigned short *Key(unsigned int i)
    {
        return (unsigned short *)(data + i * stride);
    }
    void FindKeyPair(void *key0, void *key1, float *blend, unsigned short time, unsigned short *cache);
    float SampleFloatTrack(unsigned int time, unsigned short *cache, void *entry);                    // 0x00811330
    Quaternion SampleRotation(unsigned short time, unsigned short *cache, const void *entry);         // 0x008118D0
    Vector3f SampleVector3Track(unsigned int time, unsigned short *cache, const float *scale);        // 0x00811A60
    Math::PointUA4f SampleVector4Track(unsigned int time, unsigned short *cache, void *entry);        // 0x00811B20
};
} // namespace Animation
