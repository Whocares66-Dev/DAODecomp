#include <xmmintrin.h>
#include "Animation/KeyTrack.h" // verified class header (tools/adopt.py)

// The sampler uses a KeyTrack as its implicit this argument.
class AnimationVector3TrackSampler {
public:
  void *SampleVector3Track(void *out, unsigned int time, unsigned short *cache,
                           void *entry);
};

struct Vec3f {
  float x, y, z;
};

__declspec(align(16)) struct Vec4a {
  float x, y, z, w;
};

// FUNCTION: 0x00811A60
void *AnimationVector3TrackSampler::SampleVector3Track(void *out,
                                                       unsigned int time,
                                                       unsigned short *cache,
                                                       void *entry) {
  Vec4a key0;
  Vec4a key1;
  float blend;
  Animation::KeyTrack *track = (Animation::KeyTrack *)this;
  track->FindKeyPair(&key0, &key1, &blend, (unsigned short)time, cache);
  Vec3f *o = (Vec3f *)out;
  const Vec3f *e = (const Vec3f *)entry;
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
  *(__m128 *)out = _mm_add_ps(*(__m128 *)&t2, *(__m128 *)&t1);
  double oldx = o->x;
  o->x = e->x;
  o->x *= oldx;
  o->y = e->y * o->y;
  o->z = e->z * o->z;
  return out;
}
