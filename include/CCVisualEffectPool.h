#pragma once
#include "ChunkPool.h"
#include "CCVisualEffect.h"

class CCVisualEffectPool : public ChunkPool<CCVisualEffect>
{
  public:
    CCVisualEffect *NewEffect();
};
