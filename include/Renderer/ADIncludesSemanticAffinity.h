#pragma once

// CreateAffinityDirective gives each base a distinct name and defines its
// destructor. Keep the canonical header available under ADAttributeAffinity's
// expected name when both headers are included by that factory.
#ifdef IAffinityDirective
#pragma push_macro("IAffinityDirective")
#undef IAffinityDirective
#define IAffinityDirective IAffinityDirective_ADAttributeAffinity
#include "Renderer/IAffinityDirective.h"
#pragma pop_macro("IAffinityDirective")
namespace Renderer
{
class IAffinityDirective_ADIncludesSemanticAffinity : public IAffinityDirective_ADAttributeAffinity
{
  public:
    virtual ~IAffinityDirective_ADIncludesSemanticAffinity();
};
} // namespace Renderer
#else
#include "Renderer/IAffinityDirective.h"
#endif

namespace Renderer
{
class ADIncludesSemanticAffinity : public Renderer::IAffinityDirective
{
  public:
    virtual bool Matches(void *node); // override slot 1, matched, 0x0046E380
    virtual void vf08();              /* override slot 2, not yet matched */
    virtual int GetKind();
    ADIncludesSemanticAffinity(const wchar_t *name);
    int affinity;      // +0x4 own, 2 files
    int cachedSlot;    // +0x8 own, 2 files
    bool cachedResult; // +0xC own, 2 files
};
} // namespace Renderer
