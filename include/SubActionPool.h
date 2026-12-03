#pragma once
// RunCurrentCommand still renames the pool's former local SubAction
// declaration.
#pragma push_macro("SubAction")
#undef SubAction
#include "ChunkPool.h"
#include "SubAction.h"

class SubActionPool : public ChunkPool<SubAction>
{
  public:
    SubAction *New();
};
#pragma pop_macro("SubAction")
