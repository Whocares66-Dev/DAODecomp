class Animation {
public:
  int pad0[4];
  float *unk10;

  bool AnyTrackHasKey(void *base, unsigned int count, int stride, int start);
  float AccumulateOverrideFloat(float *out, void *entries, unsigned int count,
                                void *tracks, unsigned int trackBase);
  void ApplyAdditiveFloat(float *out, void *entries, unsigned int count,
                          void *tracks, unsigned int base);
  void BlendTreeFloat(float *out, void *nodes, unsigned int count, void *tracks,
                      unsigned int trackBase);
  void AccumulateWeightedFloat(float *accum, float *value, float *totalWeight,
                               float weight);
  float *GetNeutralFloat();

  void UpdateFloatController(void *p1, unsigned int p2, void *p3,
                             unsigned int p4, void *p5, unsigned int p6,
                             void *p7, unsigned int p8, int p9, int p10,
                             unsigned int p11);
};

// FUNCTION: 0x00544F30
void Animation::UpdateFloatController(void *p1, unsigned int p2, void *p3,
                                      unsigned int p4, void *p5,
                                      unsigned int p6, void *p7,
                                      unsigned int p8, int p9, int p10,
                                      unsigned int p11) {
  float a;
  float b;
  if (AnyTrackHasKey(p7, p8, p9, p11) == 1) {
    a = *GetNeutralFloat();
    b = *GetNeutralFloat();
    float w = AccumulateOverrideFloat(&a, p3, p4, p7, p11);
    if (w < 1.0f) {
      BlendTreeFloat(&b, p1, p2, p7, p11);
      if (w > 0.0f) {
        float weight = w;
        float total = 1.0f - w;
        AccumulateWeightedFloat(&b, &a, &total, weight);
      }
    } else {
      b = a;
    }
    ApplyAdditiveFloat(&b, p5, p6, p7, p11);
    *unk10 = b;
  }
}
