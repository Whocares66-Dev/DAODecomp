#pragma once
#ifdef IAffinityDirective
// CreateAffinityDirective supplies a destructor for its private base name.
#pragma push_macro("IAffinityDirective")
#undef IAffinityDirective
#include "Renderer/IAffinityDirective.h"
namespace Renderer
{
class IAffinityDirective_ADNoShadowCastAffinity : public IAffinityDirective
{
  public:
    virtual ~IAffinityDirective_ADNoShadowCastAffinity();
};
} // namespace Renderer
#pragma pop_macro("IAffinityDirective")
#else
#include "Renderer/IAffinityDirective.h"
#endif

namespace Renderer
{

class ADNoShadowCastAffinity : public IAffinityDirective
{
  public:
    virtual bool Matches(void *node)
    {
        return static_cast<const ADNoShadowCastAffinity *>(this)->Matches(node);
    }
    bool Matches(void *node) const;
    virtual void vf08();
    virtual int GetKind();
};
} // namespace Renderer
