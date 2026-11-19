// Candidate for 0x00870130 D3DDriver::D3DIndexStreamDriver::Unlock.

struct IDirect3DIndexBuffer9;

namespace D3DDriver {
class D3DIndexStreamDriver {
public:
    void Unlock();

    int pad0[12];                       // 0x00..0x2F
    bool locked;                        // 0x30
    char pad1[3];                       // 0x31..0x33
    IDirect3DIndexBuffer9* indexBuffer; // 0x34
};
}

// FUNCTION: 0x00870130
void D3DDriver::D3DIndexStreamDriver::Unlock()
{
    if (locked) {
        locked = false;
        IDirect3DIndexBuffer9* buffer = indexBuffer;
        void* const* vtbl = *(void* const* const*)buffer;
        ((void (__stdcall*)(IDirect3DIndexBuffer9*))vtbl[12])(buffer);
    }
}
