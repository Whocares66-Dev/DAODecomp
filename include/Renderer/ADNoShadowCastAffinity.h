#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{

class ADNoShadowCastAffinity : public IAffinityDirective
{
  public:
    virtual bool Matches(Graphics::IRenderableNode *node);
    virtual bool vf08();
    virtual int GetKind();
};
} // namespace Renderer
