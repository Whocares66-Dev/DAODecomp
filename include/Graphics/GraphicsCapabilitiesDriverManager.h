#pragma once
// Graphics::GraphicsCapabilitiesDriverManager: the abstract base of
// D3DDriver::D3DGraphicsCapabilitiesDriverManager (RTTI class hierarchy: that
// class, then this one; no further base). Size 4: its only member is the
// vftable pointer, since the derived class adds its first member (direct3D9) at
// +4 (structs.csv, `push 8` before the constructor at 0x008653D5). vftable
// 0x00B2DACC (the base's own, written by its deleting destructor 0x00865210
// before the delete): 2 slots, slot 0 the scalar deleting destructor
// 0x00865210, slot 1 __purecall (0x008E17D6); the derived vftable 0x00B2DAD8
// fills slot 1 with folded return true 0x004137C0 (`mov al,1; ret`: a bool, no
// arguments).
namespace Graphics
{
class GraphicsCapabilitiesDriverManager
{
  public:
    virtual ~GraphicsCapabilitiesDriverManager() // slot 0: the scalar deleting destructor 0x00865210
    {
    }
    virtual bool vf04() = 0; // slot 1 (the library leaves it unnamed)
};
typedef char GraphicsCapabilitiesDriverManager_size[sizeof(GraphicsCapabilitiesDriverManager) == 4 ? 1 : -1];
} // namespace Graphics
