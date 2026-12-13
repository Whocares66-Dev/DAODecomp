#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
class ADClassAffinity : public IAffinityDirective
{
  public:
    explicit ADClassAffinity(unsigned long long categories) : mask(categories)
    {
    }
    virtual bool Matches(Graphics::IRenderableNode *node);
    virtual bool vf08();
    virtual void Merge(IAffinityDirective *other);
    virtual int GetKind();
    unsigned long long mask; // +0x08, aligned after the vptr
};
} // namespace Renderer
