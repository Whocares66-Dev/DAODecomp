// Candidate for 0x008700C0 D3DDriver::D3DIndexStreamDriver::Lock.

struct IDirect3DIndexBuffer9;

namespace D3DDriver {
class D3DIndexStreamDriver {
public:
    void* Lock(unsigned int offset, unsigned int size, unsigned int flags);

    int pad0[6];                        // 0x00..0x17
    bool dirty;                         // 0x18
    char pad1[23];                      // 0x19..0x2F
    bool locked;                        // 0x30
    char pad2[3];                       // 0x31..0x33
    IDirect3DIndexBuffer9* indexBuffer; // 0x34
};
}

// FUNCTION: 0x008700C0
void* D3DDriver::D3DIndexStreamDriver::Lock(unsigned int offset, unsigned int size, unsigned int flags)
{
    locked = true;
    dirty = true;
    IDirect3DIndexBuffer9* buffer = indexBuffer;
    unsigned int a = (flags & 1) * 2;
    a = (a | (flags & 0xc)) * 16;
    a = (a | (flags & 0x10)) * 4;
    a = (a | (flags & 0x20)) * 8;
    unsigned int mapped = (a | (flags & 2)) * 8;
    void* const* vtbl = *(void* const* const*)buffer;
    ((int (__stdcall*)(IDirect3DIndexBuffer9*, unsigned int, unsigned int, unsigned int*, unsigned int))vtbl[11])(buffer, offset, size, &flags, mapped);
    return (void*)flags;
}
