#pragma once

#include "ILayoutPolicy.h"

class CFixedPolicy : public ILayoutPolicy
{
  public:
    virtual void Decide(EC::ChunkManager *layout, EC::ChunkViewer *viewer, IRoomLayout *chunk, int *outState);
    int fixedState;
};
