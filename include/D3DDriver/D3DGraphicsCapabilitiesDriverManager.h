#pragma once
// Drafted by tools/gen_headers.py for
// D3DDriver::D3DGraphicsCapabilitiesDriverManager: verify and fix; every line
// is from what matched files prove. sizeof 0x8 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include <stddef.h>

namespace D3DDriver {
class D3DGraphicsCapabilitiesDriverManager {
public:
  // base Graphics::GraphicsCapabilitiesDriverManager has no header yet: its two
  // slots are declared here
  D3DGraphicsCapabilitiesDriverManager(void *d3d)
      : direct3D9(d3d) {
  } // inline in D3DGraphicsDriverManager::Initialize 0x008653C0: vftable
    // 0x00B2DAD8, then the IDirect3D9 at +4
  virtual ~D3DGraphicsCapabilitiesDriverManager() {
  }                    // slot 0, 0x00865210 (the base's deleting destructor)
  virtual bool vf04(); // slot 1, 0x004137C0 (Stub::ReturnTrue)

  void *direct3D9; // +0x4 structs.csv
};
} // namespace D3DDriver
typedef char D3DDriver__D3DGraphicsCapabilitiesDriverManager_off_direct3D9
    [offsetof(D3DDriver::D3DGraphicsCapabilitiesDriverManager, direct3D9) == 0x4
         ? 1
         : -1];
typedef char D3DDriver__D3DGraphicsCapabilitiesDriverManager_size
    [sizeof(D3DDriver::D3DGraphicsCapabilitiesDriverManager) == 0x8 ? 1 : -1];
