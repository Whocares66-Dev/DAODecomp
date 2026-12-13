#pragma once

#include "ILayoutPolicy.h"

class CFixedPolicy : public ILayoutPolicy
{
  public:
    explicit CFixedPolicy(int value) : ILayoutPolicy(0), fixedState(value)
    {
    }

    virtual void Decide(EC::ChunkManager *layout, EC::ChunkViewer *viewer, IRoomLayout *chunk, int *outState);
    int fixedState;
};
