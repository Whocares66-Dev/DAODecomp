#pragma once
#include "ECBase/ECDynArray.h"

class AnimBase;

class AnimWeightRequests
{
  public:
    struct Request
    {
        Request() : weight(0.0f), kind(0)
        {
        }
        float weight;
        int kind;
    };
    void Apply(float blendTime);
    ~AnimWeightRequests();
    AnimWeightRequests(AnimBase *owner, unsigned int animId);
    void SetRequest(unsigned int slot, int mode, float weight, float blendTime);
    AnimBase *owner;                      // +0x0
    unsigned int animId;                  // +0x4
    ECBase::ECDynArray<Request> requests; // +0x8
    bool started;                         // +0x18
    char pad_0019[0xF];                   // +0x19 to the end, unproven
};
