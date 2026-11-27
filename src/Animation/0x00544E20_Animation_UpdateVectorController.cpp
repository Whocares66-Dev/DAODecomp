// Candidate for 0x00544E20 Animation::UpdateVectorController.
#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
  float x, y, z, w;
};

class Animation {
public:
  bool AnyTrackHasKey(void *base, unsigned int count, int stride, int start);
  float *GetNeutralVector3();
  float AccumulateOverrideVector3(Vec4 *out, void *entries, unsigned int count,
                                  void *tracks, unsigned int base);
  void BlendTreeVector3(Vec4 *out, void *entries, unsigned int count,
                        void *tracks, unsigned int base);
  void ApplyAdditiveVector3(Vec4 *out, void *entries, unsigned int count,
                            void *tracks, unsigned int base);
  void AccumulateWeightedVector3(Vec4 *accum, Vec4 *sample, float *totalWeight,
                                 float weight);

  void UpdateVectorController(void *p1, unsigned int p2, void *p3,
                              unsigned int p4, void *p5, unsigned int p6,
                              void *p7, unsigned int p8, int p9, int p10,
                              unsigned int p11);

private:
  int pad0[4];
  Vec4 *outVector; // +0x10
};

// FUNCTION: 0x00544E20
void Animation::UpdateVectorController(void *p1, unsigned int p2, void *p3,
                                       unsigned int p4, void *p5,
                                       unsigned int p6, void *p7,
                                       unsigned int p8, int p9, int p10,
                                       unsigned int p11) {
  Vec4 a;
  Vec4 b;
  if (AnyTrackHasKey(p7, p8, p9, p11) == 1) {
    float *n = GetNeutralVector3();
    a.x = n[0];
    a.y = n[1];
    a.z = n[2];
    n = GetNeutralVector3();
    b.x = n[0];
    b.y = n[1];
    b.z = n[2];
    float w = AccumulateOverrideVector3(&a, p3, p4, p7, p11);
    if (w < 1.0f) {
      BlendTreeVector3(&b, p1, p2, p7, p11);
      if (w > 0.0f) {
        float weight = w;
        float total = 1.0f - w;
        AccumulateWeightedVector3(&b, &a, &total, weight);
      }
    } else {
      *(__m128 *)&b = *(__m128 *)&a;
    }
    ApplyAdditiveVector3(&b, p5, p6, p7, p11);
    *(__m128 *)outVector = *(__m128 *)&b;
  }
}
