#pragma once
#include <windows.h>

// CreateAffinityDirective gives each base a separate name and defines its
// destructor. Its later ADAttributeAffinity include uses the same verified
// header.
#ifdef IAffinityDirective
#pragma push_macro("IAffinityDirective")
#undef IAffinityDirective
#define IAffinityDirective IAffinityDirective_ADAttributeAffinity
#include "Renderer/IAffinityDirective.h"
#pragma pop_macro("IAffinityDirective")
namespace Renderer
{
class IAffinityDirective_ADSemanticNameAffinity : public IAffinityDirective_ADAttributeAffinity
{
  public:
    virtual ~IAffinityDirective_ADSemanticNameAffinity();
};
} // namespace Renderer
#else
#include "Renderer/IAffinityDirective.h"
#endif

namespace Renderer
{
class ADSemanticNameAffinity : public Renderer::IAffinityDirective
{
  public:
    virtual bool Matches(void *node); // override slot 1, matched, 0x0046E350
    virtual void vf08();              /* override slot 2, not yet matched */
    ADSemanticNameAffinity(const wchar_t *name);
    virtual int GetKind() { return 4; }
    int unk4; // +0x4 own, 2 files; also: ? unk4 (own, 1 files)
};
} // namespace Renderer
