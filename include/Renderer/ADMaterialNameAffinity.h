#pragma once
#include "ECBase/ECString.h"
// The factory renames the base and supplies its destructor in that translation
// unit.
#pragma push_macro("IAffinityDirective")
#ifdef IAffinityDirective
#undef IAffinityDirective
#include "Renderer/IAffinityDirective.h"
#else
#include "Renderer/IAffinityDirective.h"
namespace Renderer
{
inline IAffinityDirective::~IAffinityDirective()
{
}
} // namespace Renderer
#endif
namespace Renderer
{
class ADMaterialNameAffinity : public IAffinityDirective
{
  public:
    virtual ~ADMaterialNameAffinity();
    virtual bool Matches(void *node);
    virtual void vf08();
    virtual void Merge(void *other);
    virtual int GetKind();
    ADMaterialNameAffinity(const wchar_t *name);
    ECBase::ECString name;
};
} // namespace Renderer
#pragma pop_macro("IAffinityDirective")
