#pragma once
// Graphics::GraphicsCapabilitiesDriverManager: abstract base (RTTI: no bases; the exe has the COL 0x00B82E48 and the
// vftable 0x00B2DACC, which only the base's deleting destructor 0x00865210 uses: it stores the pointer and frees
// the object, touching no member). 2 slots: 0 the scalar deleting destructor 0x00865210, 1 _purecall (0x008E17D6).
// Its size is not settled by the exe: no allocation or constructor of the base itself exists (D3DGraphicsCapability-
// DriverManager, 0x8 bytes, allocated at 0x008653D7, is the only derived class), so only the vptr at +0 is proven
// and no member is declared.
namespace Graphics {
class GraphicsCapabilitiesDriverManager {
public:
    virtual ~GraphicsCapabilitiesDriverManager();  // slot 0, 0x00865210 (scalar deleting destructor)
    virtual bool vf04() = 0;  // slot 1, _purecall in the base's vftable (the derived class's 0x004137C0 returns true)
};
}
