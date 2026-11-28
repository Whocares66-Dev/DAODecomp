#pragma once

#include "ILayoutPolicy.h"

class CFixedPolicy : public ILayoutPolicy
{
  public:
    virtual void Decide(Layout *layout, int viewer, Chunk *chunk, int *outState);
    int unk8;
};
