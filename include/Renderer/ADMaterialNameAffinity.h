#pragma once
#include "ECBase/ECString.h"
#include "Renderer/IAffinityDirective.h"
namespace Renderer
{
class ADMaterialNameAffinity : public IAffinityDirective
{
  public:
    virtual ~ADMaterialNameAffinity();
    virtual bool Matches(void *node);
    virtual bool vf08();
    virtual void Merge(void *other);
    virtual int GetKind();
    ADMaterialNameAffinity(const wchar_t *name);
    ECBase::ECString name;
};
} // namespace Renderer
