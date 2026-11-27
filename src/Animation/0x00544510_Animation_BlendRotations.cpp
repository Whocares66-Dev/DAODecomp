// Candidate for 0x00544510 Animation::BlendRotations.

#include "Animation/ModelAnimationNode.h" // verified class header (tools/adopt.py)
namespace Animation {
struct Quat {
  float x;
  float y;
  float z;
  float w;
};
float *__fastcall GetNeutralRotation(void *context);
template <class T> struct RotationArgument {
  T *value;
};
void __fastcall AccumulateWeightedRotation(void *context,
                                           RotationArgument<float> accum,
                                           RotationArgument<Quat> quat,
                                           RotationArgument<float> totalWeight,
                                           float weight);

float __fastcall BlendRotations(void *context, void *, float *out,
                                void *entries, unsigned int count, void *tracks,
                                unsigned int trackBase);
} // namespace Animation

// FUNCTION: 0x00544510
float __fastcall Animation::BlendRotations(void *context, void *, float *out,
                                           void *entries, unsigned int count,
                                           void *tracks,
                                           unsigned int trackBase) {
  float total;
  Animation::Quat sample;
  Animation::Quat buf;
  float *pfVar2 = GetNeutralRotation(context);
  sample.x = pfVar2[0];
  sample.y = pfVar2[1];
  sample.z = pfVar2[2];
  sample.w = pfVar2[3];
  total = 0.0f;
  pfVar2 = GetNeutralRotation(context);
  out[0] = pfVar2[0];
  out[1] = pfVar2[1];
  out[2] = pfVar2[2];
  out[3] = pfVar2[3];
  if (count > 0) {
    float *p = (float *)((char *)entries + 0xc);
    unsigned int n = count;
    do {
      float weight = *p;
      unsigned int idx = *(unsigned short *)(p + 1);
      if (idx != 0xffffffff && weight > 0.0f) {
        unsigned int *track =
            (unsigned int *)((char *)tracks + (idx + trackBase) * 8);
        Animation::ModelAnimationNode *keys =
            (Animation::ModelAnimationNode *)track[0];
        if (keys != 0) {
          float *s = (float *)keys->SampleRotation(
              (void *)&buf, *(unsigned short *)((char *)p + 6),
              (unsigned short *)(track + 1), (int)(p - 3));
          sample.x = s[0];
          sample.y = s[1];
          sample.z = s[2];
          sample.w = s[3];
          RotationArgument<float> accum = {out};
          RotationArgument<Quat> rotation = {&sample};
          RotationArgument<float> totalWeight = {&total};
          AccumulateWeightedRotation(context, accum, rotation, totalWeight,
                                     weight);
        }
      }
      p += 5;
      n = n - 1;
    } while (n != 0);
  }
  return total;
}
