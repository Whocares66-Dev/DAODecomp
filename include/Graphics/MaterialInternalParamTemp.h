#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"

namespace Graphics
{
class MaterialParam;

// The material builder's <InternalParameter> (kind 0x40): a shader parameter
// the engine fills (a matrix, the time, a texture...). vftable 0x00AF45C4:
// Build 0x0050B4C0, ReadAttributes 0x0050A720, GetKind, GetParam 0x005097F0.
// 0x68 bytes: constructor 0x00509770, destructor 0x00509800. Its type (+8) and
// name (+0x24) setters are folded with MaterialBuilderTemp::SetName 0x0050C500
// and MaterialPassTemp::SetVertexShader 0x00509610.
class MaterialInternalParamTemp : public MaterialBuilderTemp
{
  public:
    MaterialInternalParamTemp();
    virtual ~MaterialInternalParamTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual MaterialParam *GetParam();
    void SetType(const ECBase::ECString &value);        // +0x08 (folded 0x0050C500)
    void SetParamName(const ECBase::ECString &value);   // +0x24 (folded 0x00509610)
    void SetUsage(const ECBase::ECString &value);       // 0x00509870
    void SetStage(const ECBase::ECString &value);       // 0x00509DA0
    void SetSamplerName(const ECBase::ECString &value); // 0x00509DC0
    MaterialParam *CreateParam();                       // 0x0050B360

    ECBase::ECString type; // +0x08: "Texture", "Matrix4x4f", "Float", ...
    ECBase::ECString name; // +0x24
    unsigned short stage;  // +0x40
    unsigned short pad42;
    ECBase::ECString samplerName; // +0x44
    MaterialParam *param;         // +0x60, built by Build
    int usage;                    // +0x64
};
} // namespace Graphics
