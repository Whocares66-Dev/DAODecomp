#include <d3d9.h>
#include <string.h>

namespace D3DDriver {
class D3DIndexStreamDriver {
public:
    void OnDeviceReset(IDirect3DDevice9* target);
};
}

template<class T>
__forceinline T& At(const void* self, int off)
{
    return *(T*)((char*)self + off);
}

// FUNCTION: 0x0086FF90
void D3DDriver::D3DIndexStreamDriver::OnDeviceReset(IDirect3DDevice9* target)
{
    if (At<unsigned char>(this, 8) != 0) {
        At<unsigned char>(this, 8) = 0;
        IDirect3DIndexBuffer9* ib = 0;
        target->CreateIndexBuffer(At<unsigned>(this, -8), At<unsigned>(this, 0x14),
               (D3DFORMAT)At<unsigned>(this, -4), D3DPOOL_DEFAULT, &ib, 0);
        if (At<void*>(this, 0x18) != 0 && ib != 0) {
            void* data = 0;
            ib->Lock(0, 0, &data, 0);
            memcpy(data, At<void*>(this, 0x18), At<unsigned>(this, -8));
            ib->Unlock();
            At<unsigned char>(this, -0xc) = 0;
        }
        At<IDirect3DIndexBuffer9*>(this, 0x10) = ib;
    }
}
