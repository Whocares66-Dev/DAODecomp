#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Renderer
{

class ADNodeShadowCasterAffinity : public IAffinityDirective
{
  public:
    ADNodeShadowCasterAffinity(int partition);
    virtual bool Matches(void *node)
    {
        return static_cast<const ADNodeShadowCasterAffinity *>(this)->Matches(node);
    }
    bool Matches(void *node) const;
    virtual bool vf08();
    virtual void Merge(void *other);
    virtual int GetKind() { return 7; }
    unsigned unk4;
};
} // namespace Renderer
