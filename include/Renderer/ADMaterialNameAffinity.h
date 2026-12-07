#pragma once
#include "ECBase/ECString.h"
#include "Renderer/IAffinityDirective.h"
namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
class ADMaterialNameAffinity : public IAffinityDirective
{
  public:
    virtual ~ADMaterialNameAffinity();
    virtual bool Matches(Graphics::IRenderableNode *node);
    virtual bool vf08();
    virtual void Merge(IAffinityDirective *other);
    virtual int GetKind();
    ADMaterialNameAffinity(const wchar_t *name);
    ECBase::ECString name;
};
} // namespace Renderer
