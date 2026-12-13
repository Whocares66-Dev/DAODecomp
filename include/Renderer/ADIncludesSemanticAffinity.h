#pragma once

#include "Renderer/IAffinityDirective.h"

namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
class ADIncludesSemanticAffinity : public IAffinityDirective
{
  public:
    virtual bool Matches(Graphics::IRenderableNode *node); // override slot 1, matched, 0x0046E380
    virtual bool vf08();                                   // slot 2, folded with ReturnFalse
    virtual int GetKind();
    ADIncludesSemanticAffinity(const wchar_t *name);
    int semanticId;           // +0x4
    int cachedMaterialSerial; // +0x8
    bool cachedResult;        // +0xC
};
} // namespace Renderer
