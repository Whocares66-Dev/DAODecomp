#pragma once
#include "Graphics/MaterialShader.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Resources.h"

namespace Graphics
{
class MemoryFootprintTally;
class VertexShader; // the driver's vertex shader object (GraphicsDriver slot 35
                    // creates it, slot 36 destroys it)

// 0x74 bytes (MaterialShaderManager's loader allocates 0x74): MaterialShader,
// then the SynchSafePointerList at +0x30 (vbtable 0x00AF40C8: its
// SynchSafePointerListBase at +0x3C, vftable 0x00AF40A4). vftable 0x00AF40B0.
class MaterialVertexShader : public MaterialShader, public Multithreading::SynchSafePointerList<MaterialVertexShader>
{
  public:
    MaterialVertexShader(const ECBase::ECString *name);      // 0x004FD340 (kind 1)
    virtual ~MaterialVertexShader();                         // 0x004FD220
    virtual void GetMemoryFootprint(int *total, int *video); // 0x004FD110 (one body with the pixel shader's)
    virtual bool Bind();                                     // 0x004FD0D0
    virtual bool IsValid();                                  // 0x004FCCA0 (one body with the pixel shader's)
    virtual bool Create(Resources resource);                 // 0x004FD030
    void ApplyParameters(MemoryFootprintTally *tally);       // 0x004FD0F0
    VertexShader *GetDeviceShader();                         // 0x00A53690 (out of line, folded getter of +0x34)
    VertexShader *deviceShader;                              // +0x34
    unsigned int byteSize;                                   // +0x38
};
} // namespace Graphics
