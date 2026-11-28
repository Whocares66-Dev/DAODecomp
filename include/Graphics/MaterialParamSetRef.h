#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"

namespace Graphics
{
// The material builder's <ParameterSetRef> (kind 0x2000). vftable 0x00AF4B9C:
// Build (the folded empty 0x005BDCF0), ReadAttributes 0x0050A250, GetKind. 0x24
// bytes: constructor 0x0050A190. The builder's EndElement looks the set up by
// the name at +8.
class MaterialParamSetRef : public MaterialBuilderTemp
{
  public:
    MaterialParamSetRef();
    virtual ~MaterialParamSetRef();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t **attributes);

    ECBase::ECString name; // +0x08
};
} // namespace Graphics
