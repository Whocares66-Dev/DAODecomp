#pragma once
#include "Renderer/ADNodeShadowCasterAffinity.h"

namespace Renderer
{
class ADNodeInvisibleShadowCasterAffinity : public ADNodeShadowCasterAffinity
{
  public:
    ADNodeInvisibleShadowCasterAffinity(int partition);
    virtual bool Matches(void *node);
    virtual bool vf08();
    virtual void Merge(void *other);
    virtual int GetKind()
    {
        return 8;
    }
};
} // namespace Renderer
