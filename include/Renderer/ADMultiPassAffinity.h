#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
class ADMultiPassAffinity : public IAffinityDirective
{
  public:
    ADMultiPassAffinity();
    explicit ADMultiPassAffinity(char value) : multiPass(value)
    {
    }
    virtual bool Matches(Graphics::IRenderableNode *node); // override slot 1, matched, 0x0046E670
    virtual bool vf08();              /* override slot 2, not yet matched */
    virtual int GetKind();
    char multiPass;
};
} // namespace Renderer
