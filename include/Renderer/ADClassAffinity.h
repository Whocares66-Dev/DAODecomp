#pragma once
#ifdef IAffinityDirective
// CreateAffinityDirective includes both affinity headers under private base
// names.
#pragma push_macro("IAffinityDirective")
#undef IAffinityDirective
#include "Renderer/IAffinityDirective.h"
namespace Renderer
{
typedef IAffinityDirective IAffinityDirective_ADAttributeAffinity;
#pragma pop_macro("IAffinityDirective")
typedef IAffinityDirective_ADAttributeAffinity IAffinityDirective;
} // namespace Renderer
#else
#include "Renderer/IAffinityDirective.h"
#endif

namespace Renderer
{
class ADClassAffinity : public IAffinityDirective
{
  public:
    virtual bool Matches(void *node);
    virtual void vf08();
    virtual void Merge(void *other);
    virtual int GetKind();
    unsigned int unk4;
    union {
        unsigned long long mask;
        struct
        {
            unsigned int unk8;
            unsigned int unkC;
        };
    };
};
} // namespace Renderer
