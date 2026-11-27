#include "Animation/KeyTrack.h" // verified class header (tools/adopt.py)
class AnimationFloatTrack {
public:
  float SampleFloatTrack(unsigned int time, unsigned short *cache, void *entry);
};

// FUNCTION: 0x00811330
float AnimationFloatTrack::SampleFloatTrack(unsigned int time,
                                            unsigned short *cache,
                                            void *entry) {
  float local;
  reinterpret_cast<Animation::KeyTrack *>(this)->FindKeyPair(
      (unsigned int *)&time, &local, (float *)&cache, time, cache);
  float x = *(float *)&cache;
  float t = *(float *)&time;
  return (1.0f - x) * t + local * x;
}
