#pragma once

#include "Renderer/IAffinityDirective.h"

namespace Renderer
{
class ADIncludesSemanticAffinity : public Renderer::IAffinityDirective
{
  public:
    virtual bool Matches(void *node); // override slot 1, matched, 0x0046E380
    virtual bool vf08();              /* override slot 2, not yet matched */
    virtual int GetKind();
    ADIncludesSemanticAffinity(const wchar_t *name);
    int affinity;      // +0x4 own, 2 files
    int cachedSlot;    // +0x8 own, 2 files
    bool cachedResult; // +0xC own, 2 files
};
} // namespace Renderer
