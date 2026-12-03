#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Renderer
{

class ADNoShadowCastAffinity : public IAffinityDirective
{
  public:
    virtual bool Matches(void *node);
    virtual bool vf08();
    virtual int GetKind();
};
} // namespace Renderer
