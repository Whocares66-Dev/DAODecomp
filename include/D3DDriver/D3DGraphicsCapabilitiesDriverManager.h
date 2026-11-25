#pragma once
// Drafted by tools/gen_headers.py for D3DDriver::D3DGraphicsCapabilitiesDriverManager: verify and fix; every line is from what matched files prove.
// sizeof 0x8 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>

namespace D3DDriver {
class D3DGraphicsCapabilitiesDriverManager {
public:
    // virtual void vf04();  // override slot 1, 0x004137C0 (not declared: base has no header)

    char pad_0000[0x4];  // +0x0 nothing proves a field here
    void* direct3D9;  // +0x4 structs.csv
};
}
typedef char D3DDriver__D3DGraphicsCapabilitiesDriverManager_off_direct3D9[offsetof(D3DDriver::D3DGraphicsCapabilitiesDriverManager, direct3D9) == 0x4 ? 1 : -1];
typedef char D3DDriver__D3DGraphicsCapabilitiesDriverManager_size[sizeof(D3DDriver::D3DGraphicsCapabilitiesDriverManager) == 0x8 ? 1 : -1];
