#pragma once

#include "AnimBaseWield.h"

class AnimBaseHead : public AnimBaseWield
{
  public:
    virtual ~AnimBaseHead();
    AnimBaseHead();
};

// Factory 0x00A61770 allocates 0x240 bytes for this type.
typedef char AnimBaseHead_size_must_be_0x240[sizeof(AnimBaseHead) == 0x240 ? 1 : -1];
