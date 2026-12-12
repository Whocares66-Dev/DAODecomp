#pragma once

#include "GraphicsStructures/IObjectNodeFunctor.h"

namespace GraphicsStructures
{
class PhysicsNodeFunctor : public IObjectNodeFunctor
{
  public:
    virtual bool operator()(ObjectNode *node);
};
} // namespace GraphicsStructures
