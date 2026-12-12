#pragma once
#include "Graphics/MaterialShader.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Resources.h"

namespace Graphics
{
class MemoryFootprintTally;
class PixelShader; // the driver's pixel shader object (GraphicsDriver
                   // slot 33 creates it, slot 36 destroys it)

// 0x74 bytes (MaterialShaderManager's loader 0x004FE240: push 0x74 at
// 0x004FE31D): MaterialShader, then the SynchSafePointerList at +0x30 (vbtable
// 0x00AF40C8: its SynchSafePointerListBase at +0x3C, vftable 0x00AF4070).
// vftable 0x00AF407C.
class MaterialPixelShader : public MaterialShader, public Multithreading::SynchSafePointerList<MaterialPixelShader>
{
  public:
    MaterialPixelShader(const ECBase::ECString *name);       // 0x004FCF50 (kind 2)
    virtual ~MaterialPixelShader();                          // 0x004FCE20
    virtual void GetMemoryFootprint(int *total, int *video); // 0x004FD110
    virtual bool Bind();                                     // 0x004FCC80
    virtual bool IsValid();                                  // 0x004FCCA0
    virtual bool Create(Resources resource);                 // 0x004FCBE0
    void ApplyParameters(MemoryFootprintTally *tally);       // 0x004FCCC0
    PixelShader *GetDeviceShader();                          // 0x00A53690 (out of line, folded getter of +0x34;
                                                             // BinkVideo::CreateDrawResources 0x004D7540)
    PixelShader *deviceShader;                               // +0x34
    unsigned int byteSize;                                   // +0x38
};
} // namespace Graphics
