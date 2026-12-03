#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Renderer
{

class ADNoShadowCastAffinity : public IAffinityDirective
{
  public:
    virtual bool Matches(void *node)
    {
        return static_cast<const ADNoShadowCastAffinity *>(this)->Matches(node);
    }
    bool Matches(void *node) const;
    virtual bool vf08();
    virtual int GetKind();
};
} // namespace Renderer
