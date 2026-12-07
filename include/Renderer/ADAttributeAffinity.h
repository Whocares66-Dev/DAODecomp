#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{

class ADAttributeAffinity : public IAffinityDirective
{
  public:
    virtual bool Matches(Graphics::IRenderableNode *node);
    virtual bool vf08();
    virtual void Merge(IAffinityDirective *other);
    virtual int GetKind();
    unsigned int attributeMask;
};
} // namespace Renderer
