#pragma once
#include "Graphics/MaterialBuilderTemp.h"

namespace Graphics
{
// An element the material builder does not know (kind 0). vftable 0x00AF4CC4:
// the base's deleting destructor 0x0050A2C0, Build and ReadAttributes the
// folded empty bodies 0x005BDCF0 / 0x00455850, GetKind. 8 bytes: constructor
// 0x0050AC70.
class MaterialUnknownTemp : public MaterialBuilderTemp
{
  public:
    // 0x0050AC70. StartElement 0x0050D090 has no cleanup state around its new:
    // the body is in the same source file (MaterialBuilderXML2.cpp), so the
    // compiler knows it cannot throw
    MaterialUnknownTemp();
    virtual void Build()
    {
    }
    virtual void ReadAttributes(const wchar_t **attributes)
    {
    }
};
} // namespace Graphics
