#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"

namespace Graphics {
// The material builder's <RequiredStreamData> (kind 0x80). vftable 0x00AF4BE4: Build (the folded empty 0x005BDCF0),
// ReadAttributes 0x00509230, GetKind, GetName (folded getter of +8), SetName (folded 0x0050C500). 0x24 bytes:
// constructor 0x0050A3C0, destructor 0x0050A420.
class MaterialRequiredStreamTemp : public MaterialBuilderTemp {
public:
    MaterialRequiredStreamTemp();
    virtual ~MaterialRequiredStreamTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual const ECBase::ECString* GetName();      // slot 4 (folded 0x004F9390)
    virtual void SetName(const ECBase::ECString& name);

    ECBase::ECString name;                          // +0x08
};
}
