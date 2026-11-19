struct IDirect3DVertexBuffer9;
typedef int (__stdcall *VBLockFn)(IDirect3DVertexBuffer9* self, unsigned offset, unsigned size, void** data, unsigned flags);

struct IDirect3DVertexBuffer9 {
    VBLockFn* vtbl;
};

namespace D3DDriver {
class D3DVertexStreamDriver {
public:
    int pad0[6];                        // 0x00..0x17
    bool unk18;                         // 0x18
    unsigned char pad1[0x13];           // 0x19..0x2b
    bool locked;                        // 0x2c
    bool pad2;
    bool pad3;
    bool pad4;
    IDirect3DVertexBuffer9* vertexBuffer; // 0x30

    void* Lock(unsigned offset, unsigned size, unsigned flags);
};
}

// FUNCTION: 0x00870020
void* D3DDriver::D3DVertexStreamDriver::Lock(unsigned offset, unsigned size, unsigned flags)
{
    if (locked == true)
        return 0;
    locked = true;
    unk18 = true;
    unsigned m = flags & 1;
    m += m;
    m = (m | (flags & 0xc)) * 16;
    m |= flags & 0x10;
    m *= 4;
    m |= flags & 0x20;
    m *= 8;
    m |= flags & 2;
    m *= 8;
    IDirect3DVertexBuffer9* vb = vertexBuffer;
    VBLockFn* vt = vb->vtbl;
    vt[11](vb, offset, size, (void**)&flags, m);
    return (void*)flags;
}
