#pragma once
// D3DDriver::D3DGraphicsCapabilitiesDriverManager: sizeof 0x8 (structs.csv);
// RTTI: this class, then Graphics::GraphicsCapabilitiesDriverManager.
#include "Graphics/GraphicsCapabilitiesDriverManager.h"

struct IDirect3D9;

namespace D3DDriver
{
class D3DGraphicsCapabilitiesDriverManager : public Graphics::GraphicsCapabilitiesDriverManager
{
  public:
    D3DGraphicsCapabilitiesDriverManager(IDirect3D9 *d3d) : direct3D9(d3d)
    {
    } // inline in D3DGraphicsDriverManager::Initialize 0x008653C0: vftable
      // 0x00B2DAD8, then the IDirect3D9 at +4
    virtual ~D3DGraphicsCapabilitiesDriverManager()
    {
    } // slot 0, 0x00865210 (the base's deleting destructor)
    virtual bool vf04(); // slot 1, 0x004137C0 (Stub::ReturnTrue)

    IDirect3D9 *direct3D9; // +0x4
};
} // namespace D3DDriver
