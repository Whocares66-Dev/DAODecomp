#pragma once
#include <windows.h>

#include "Renderer/IAffinityDirective.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
class ADSemanticNameAffinity : public IAffinityDirective
{
  public:
    virtual bool Matches(Graphics::IRenderableNode *node); // override slot 1, matched, 0x0046E350
    virtual bool vf08();              /* override slot 2, not yet matched */
    ADSemanticNameAffinity(const wchar_t *name);
    virtual int GetKind()
    {
        return 4;
    }
    int unk4; // +0x4
};
} // namespace Renderer
