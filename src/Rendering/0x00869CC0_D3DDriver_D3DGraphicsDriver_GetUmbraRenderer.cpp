// Candidate for 0x00869CC0 D3DDriver::D3DGraphicsDriver::GetUmbraRenderer.

#include "D3DDriver/D3DUmbraRenderer.h"

void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

namespace D3DDriver {

// The shared driver declaration does not yet expose this method or these fields.
// Its this pointer arrives in ECX, as does the argument to this fastcall entry.
// FUNCTION: 0x00869CC0
D3DUmbraRenderer* __fastcall GetUmbraRenderer(D3DGraphicsDriver* driver)
{
    if (*reinterpret_cast<D3DUmbraRenderer**>(reinterpret_cast<char*>(driver) + 0x736c) == 0) {
        *reinterpret_cast<D3DUmbraRenderer**>(reinterpret_cast<char*>(driver) + 0x736c) =
            new D3DUmbraRenderer(*reinterpret_cast<void**>(reinterpret_cast<char*>(driver) + 0x100), driver);
    }
    return *reinterpret_cast<D3DUmbraRenderer**>(reinterpret_cast<char*>(driver) + 0x736c);
}

}
