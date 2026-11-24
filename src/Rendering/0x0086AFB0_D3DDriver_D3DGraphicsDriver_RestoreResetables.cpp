#include "D3DDriver/D3DResetableRegistration.h"
#include "D3DDriver/D3DResetable.h"
#include "D3DDriver/D3DStateCache.h"

namespace D3DDriver {

struct ResetableDriverLayout {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;
    int pad1[(0x174 - 0x104) / 4];
    ECBase::ECDynArray<D3DResetable*> resetables; // proxy +0x174, first +0x178
    int pad2[(0x1ac - 0x184) / 4];
    D3DStateCache stateCache;
};
}

// FUNCTION: 0x0086AFB0
void D3DDriver::D3DGraphicsDriver::vf104() // RestoreResetables
{
    ResetableDriverLayout& layout = *reinterpret_cast<ResetableDriverLayout*>(this);
    if (layout.device != 0) {
        unsigned int count = layout.resetables.size();
        for (unsigned int i = 0; i < count; ++i) {
            typedef void (__thiscall *ResetWithDevice)(D3DResetable*, IDirect3DDevice9*);
            D3DResetable* resource = layout.resetables[i];
            (*reinterpret_cast<ResetWithDevice**>(resource))[2](resource, layout.device);
        }
        layout.stateCache.Reset(this);
    }
}
