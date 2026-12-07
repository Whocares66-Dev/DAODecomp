#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{

class ADNodeShadowCasterAffinity : public IAffinityDirective
{
  public:
    ADNodeShadowCasterAffinity(int partition);
    virtual bool Matches(Graphics::IRenderableNode *node);
    virtual bool vf08();
    virtual void Merge(IAffinityDirective *other);
    virtual int GetKind()
    {
        return 7;
    }
    unsigned partitionMask;
};
} // namespace Renderer
