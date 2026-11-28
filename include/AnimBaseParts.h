#pragma once

#include "AnimBaseHead.h"

class AnimBaseParts : public AnimBaseHead
{
  public:
    virtual ~AnimBaseParts();
    AnimBaseParts();
};

// Factory 0x00A61770 allocates 0x240 bytes for this type.
typedef char AnimBaseParts_size_must_be_0x240[sizeof(AnimBaseParts) == 0x240 ? 1 : -1];
