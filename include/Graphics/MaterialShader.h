#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"

namespace Graphics
{
class GraphicsDriver;

// A material's vertex or pixel shader, 0x30 bytes (vftable 0x00AF404C: the
// scalar deleting destructor 0x004FCD40, GetMemoryFootprint, Bind and IsValid
// pure, GetTechnique 0x004F6A80). MaterialVertexShader and MaterialPixelShader
// add the SynchSafePointerList at +0x30 (RTTI: non-virtual base at 48, its
// SynchSafePointerListBase virtual at +0x3C).
class MaterialShader : public IMemoryFootprint
{
  public:
    // 0x0050D8F0: copies the name (the pool string's copy constructor
    // 0x004C2510), marks the shader valid, takes the next serial and the current
    // driver (D3DGraphicsDriverManager's slot 7); the kind (1 vertex, 2 pixel) is
    // not stored
    MaterialShader(const ECBase::ECString *name, int kind);
    virtual ~MaterialShader(); // 0x004FCCE0
    virtual bool Bind() = 0;
    virtual bool IsValid() = 0;
    virtual int GetTechnique();  // 0x004F6A80 (folded getter: returns technique)
    ECBase::ECString *GetName(); // 0x006EF100 (out of line, folded: lea eax,[ecx+4])
    int GetSerial() const;       // 0x004ECF70 (out of line, folded getter of +0x2C)
    ECBase::ECString name;       // +0x04
    GraphicsDriver *driver;      // +0x20 (0x0050D95C)
    int technique;               // +0x24 (read by GetTechnique)
    bool valid;                  // +0x28 (0x0050D938)
    int serial;                  // +0x2C (0x0050D941)
    static int s_nextSerial;     // 0x00C31260
};
} // namespace Graphics
