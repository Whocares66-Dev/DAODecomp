#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"

namespace Graphics {
// The material builder's <LogicTest> (kind 0x200). vftable 0x00AF4BB8: the base's deleting destructor 0x0050A2C0,
// Build (the folded empty 0x005BDCF0), ReadAttributes 0x0050B1E0, GetKind, GetTestFlags (folded getter of +8).
// 0xC bytes: constructor 0x0050A2A0.
class MaterialLogicTestTemp : public MaterialBuilderTemp {
public:
    // 0x0050A2A0. StartElement 0x0050D090 has no cleanup state around its new: the body is in the same source file
    // (MaterialBuilderXML2.cpp), so the compiler knows it cannot throw
    MaterialLogicTestTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual unsigned int GetTestFlags();                    // slot 4 (folded 0x007B51E0)
    void SetShaderModel(const ECBase::ECString& value);     // 0x005095A0
    void SetDetail(const ECBase::ECString& value);          // 0x0050ADA0

    unsigned int testFlags;                                 // +0x08
};
}
