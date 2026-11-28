#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"

namespace Graphics
{
// The material builder's <Stage> (kind 0x400). vftable 0x00AF4BD0: Build (the
// folded empty 0x005BDCF0), ReadAttributes 0x005092F0, GetKind. 0x24 bytes:
// constructor 0x0050A2E0, destructor 0x0050A340. The parent pass reads the
// stage name at +8 (MaterialPassTemp::AddEffectStage).
class MaterialEffectStageTemp : public MaterialBuilderTemp
{
  public:
    MaterialEffectStageTemp();
    virtual ~MaterialEffectStageTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t **attributes);

    ECBase::ECString name; // +0x08
};
} // namespace Graphics
