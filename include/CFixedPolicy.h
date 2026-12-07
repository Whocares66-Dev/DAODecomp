#pragma once

#include "ILayoutPolicy.h"

class CFixedPolicy : public ILayoutPolicy
{
  public:
    virtual void Decide(Layout *layout, EC::ChunkViewer *viewer, IRoomLayout *chunk, int *outState);
    int fixedState;
};
