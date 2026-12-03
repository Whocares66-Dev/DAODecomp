#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Renderer
{

class ADAttributeAffinity : public IAffinityDirective
{
  public:
    virtual bool Matches(void *node);
    virtual bool vf08();
    virtual void Merge(void *other);
    virtual int GetKind();
    unsigned int attributeMask;
};
} // namespace Renderer
