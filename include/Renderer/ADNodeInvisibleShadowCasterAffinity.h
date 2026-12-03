#pragma once
#include "Renderer/ADNodeShadowCasterAffinity.h"

namespace Renderer
{
class ADNodeInvisibleShadowCasterAffinity : public ADNodeShadowCasterAffinity
{
  public:
    ADNodeInvisibleShadowCasterAffinity(int partition);
    virtual bool Matches(void *node)
    {
        return static_cast<const ADNodeInvisibleShadowCasterAffinity *>(this)->Matches(node);
    }
    bool Matches(void *node) const;
    virtual bool vf08();
    virtual void Merge(void *other);
    virtual int GetKind() { return 8; }
};
} // namespace Renderer
