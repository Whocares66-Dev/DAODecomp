#pragma once
#include "Renderer/IAffinityDirective.h"

namespace Renderer
{
#ifdef IAffinityDirective
// CreateAffinityDirective includes the canonical base under the attribute
// affinity name and supplies a destructor for each legacy base name.
class IAffinityDirective_ADMultiPassAffinity : public IAffinityDirective_ADAttributeAffinity
{
  public:
    virtual ~IAffinityDirective_ADMultiPassAffinity();
};
#endif

class ADMultiPassAffinity : public Renderer::IAffinityDirective
{
  public:
    ADMultiPassAffinity();
    virtual bool Matches(void *node); // override slot 1, matched, 0x0046E670
    virtual void vf08();              /* override slot 2, not yet matched */
    virtual int GetKind();
    char unk4;
};
} // namespace Renderer
