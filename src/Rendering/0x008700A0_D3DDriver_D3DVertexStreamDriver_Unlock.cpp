struct IDirect3DVertexBuffer9;
typedef void (__stdcall *VBUnlockFn)(IDirect3DVertexBuffer9* self);

struct IDirect3DVertexBuffer9 {
    VBUnlockFn* vtbl;
};

namespace D3DDriver {
class D3DVertexStreamDriver {
public:
    int pad0[11];                       // 0x00..0x2b
    bool locked;                        // 0x2c
    bool pad1;
    bool pad2;
    bool pad3;
    IDirect3DVertexBuffer9* vertexBuffer; // 0x30

    void Unlock();
};
}

// FUNCTION: 0x008700A0
void D3DDriver::D3DVertexStreamDriver::Unlock()
{
    if (locked) {
        locked = false;
        IDirect3DVertexBuffer9* vb = vertexBuffer;
        VBUnlockFn* vt = vb->vtbl;
        vt[12](vb);
    }
}
