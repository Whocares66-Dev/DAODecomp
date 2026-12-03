#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Renderer
{

class ADNodeShadowCasterAffinity : public IAffinityDirective
{
  public:
    ADNodeShadowCasterAffinity(int partition);
    virtual bool Matches(void *node);
    virtual bool vf08();
    virtual void Merge(void *other);
    virtual int GetKind()
    {
        return 7;
    }
    unsigned partitionMask;
};
} // namespace Renderer
