#pragma once
#include "Renderer/ADNodeShadowCasterAffinity.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
class ADNodeInvisibleShadowCasterAffinity : public ADNodeShadowCasterAffinity
{
  public:
    ADNodeInvisibleShadowCasterAffinity(int partition);
    virtual bool Matches(Graphics::IRenderableNode *node);
    virtual bool vf08();
    virtual void Merge(IAffinityDirective *other);
    virtual int GetKind()
    {
        return 8;
    }
};
} // namespace Renderer
