#pragma once

#include <string.h>
#include <stdlib.h>
#include <xmmintrin.h>

class Animation
{
  public:
    // 0x00694FE0: __thiscall with this unused (CCObject::Play 0x0069B427 sets
    // ecx, ret 8): the blend time for a length
    int BlendLength(int lengthMs, float blend);
    class KeyTrack
    {
      public:
        int count; // +0
        unsigned int unk4;
        unsigned char *data; // +8
        unsigned int stride; // +0xc
        __forceinline unsigned short *Key(unsigned int i)
        {
            return (unsigned short *)(data + i * stride);
        }
        void FindKeyPair(unsigned int *timePtr, float *keyOut, float *blendOut, unsigned int timeValue,
                         unsigned short *cacheValue);
        void FindKeyPair(void *key0, void *key1, float *blend, unsigned short time, unsigned short *cache);
    };
    // The controller routines use the neutral value at +0 and the output pointer
    // at +0x10.
    bool AnyTrackHasKey(void *base, unsigned int count, int stride,
                        int start); // 0x00544270
    float BlendRotations(void *outValue, void *entries, unsigned int count, void *tracks,
                         unsigned int trackBase); // 0x00544510
    void ApplyAdditiveRotation(void *output, void *entries, unsigned int count, void *tracks,
                               unsigned int base); // 0x00544620
    void BlendTreeRotation(void *output, void *entries, unsigned int count, void *tracks,
                           unsigned int base); // 0x00544700
    float AccumulateOverrideVector4(void *outQuat, void *layers, unsigned int count, void *tracks,
                                    unsigned int base); // 0x005448C0
    void ApplyAdditiveVector4(void *out, void *entries, unsigned int count, void *tracks,
                              unsigned int base);                                                       // 0x005449D0
    void BlendTreeVector4(void *out, void *nodes, unsigned int count, void *tracks, unsigned int base); // 0x00544AB0
    void UpdateRotationController(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5, unsigned int p6,
                                  void *p7, unsigned int p8, int p9, int p10,
                                  unsigned int p11); // 0x00545020
    void UpdateVector4Controller(void *p1, unsigned int p2, void *p3, unsigned int p4, void *p5, unsigned int p6,
                                 void *p7, unsigned int p8, int p9, int p10,
                                 unsigned int p11); // 0x00545170
    void AccumulateWeightedFloat(float *accum, float *value, float *totalWeight,
                                 float weight);                // 0x00810E30
    void AddScaledFloat(float *dest, float *src, float scale); // 0x00810E70
    float *GetNeutralFloat();                                  // 0x00810E90
    void AccumulateWeightedVector4(void *accum, void *sample, float *totalWeight,
                                   float weight);              // 0x00810F40
    void AddScaledVector4(void *dest, void *vec, float scale); // 0x00810FE0
    void AccumulateWeightedVector3(void *accum, void *sample, float *totalWeight,
                                   float weight); // 0x00811030
    void *AccumulateWeightedRotation(void *accum, void *quat, float *totalWeight,
                                     float weight); // 0x00811130
    void ComposeAdditiveRotation(void *dest, void *quat,
                                 float weight); // 0x008111E0
    float *GetNeutralVector3();                 // 0x00811270
    float *GetNeutralVector4();                 // 0x008112A0
    float *GetNeutralRotation();                // 0x008112E0
  private:
    float neutral[4];
    void *output;
};
