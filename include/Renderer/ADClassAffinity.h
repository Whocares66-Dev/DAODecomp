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
    unsigned int unk4;
    union {
        unsigned long long mask;
        struct
        {
            unsigned int maskLow;
            unsigned int maskHigh;
        };
    };
};
} // namespace Renderer
