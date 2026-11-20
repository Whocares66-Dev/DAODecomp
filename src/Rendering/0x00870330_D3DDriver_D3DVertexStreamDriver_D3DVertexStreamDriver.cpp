struct IDirect3DVertexBuffer9;
namespace Graphics {
class MemoryFootprintTally;
class RenderStream {
public:
    virtual ~RenderStream() {}
};
class VertexRenderStream : public RenderStream {
public:
};
class IMemoryFootprint {
public:
    struct Triple {
        int a, b, c;
        bool flag;
        Triple() { flag = true; c = 0; b = 0; a = 0; }
    };
    IMemoryFootprint() {
    }
    virtual ~IMemoryFootprint() {}
    int unk4;
    Triple t;
};
}

namespace D3DDriver {
class D3DGraphicsDriver;

class D3DVertexStream : public Graphics::RenderStream, public Graphics::IMemoryFootprint {
public:
    D3DVertexStream(unsigned int size) : size1C(size) {
    }
    virtual ~D3DVertexStream() {}
    virtual int vf04() { return unk4; }
    virtual void* Lock(unsigned offset, unsigned size, unsigned flags) = 0;
    virtual void Unlock() = 0;
    virtual unsigned int vf10() { return size1C; }
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally) = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    unsigned int size1C;
};

class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver* driver);
    virtual ~D3DResetable();
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset(int* target);
    virtual void OnDeviceLost(int unused);
    virtual void IsLost();
    D3DGraphicsDriver* driver;
    bool lost;
    bool registered;
};

class D3DVertexStreamDriver : public D3DVertexStream, public D3DResetable {
public:
    D3DVertexStreamDriver(IDirect3DVertexBuffer9* vb, unsigned int size, unsigned int usage, void* init, int p5, bool p6, bool p7, D3DGraphicsDriver* drv);
    virtual ~D3DVertexStreamDriver();
    virtual void* Lock(unsigned offset, unsigned size, unsigned flags);
    virtual void Unlock();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
    virtual void vf18();
    virtual void vf1C();
    virtual void GetMemoryFootprint(unsigned int* objectBytes, unsigned int* bufferBytes);
    virtual void OnDeviceReset(int* target);
    virtual void OnDeviceLost(int unused);

    bool locked;
    IDirect3DVertexBuffer9* vertexBuffer;
    unsigned int usage;
    void* shadowCopy;
    int pad3C;
    int pad40;
    int pad44;
    int frequencyMode;
    int unk4C;
};
}

void* __cdecl operator_new(unsigned int size);
void* __cdecl memset(void* dst, int value, unsigned int count);
void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

// FUNCTION: 0x00870330
D3DDriver::D3DVertexStreamDriver::D3DVertexStreamDriver(IDirect3DVertexBuffer9* vb, unsigned int size, unsigned int usage, void* init, int p5, bool p6, bool p7, D3DGraphicsDriver* drv)
    : D3DVertexStream(size), D3DResetable(drv)
{
    locked = false;
    vertexBuffer = vb;
    this->usage = usage;
    frequencyMode = 0;
    unk4C = p5;
    if (p6 == true)
        frequencyMode = 2;
    else if (p7 == true)
        frequencyMode = 1;
    void* dst = operator_new(size);
    shadowCopy = dst;
    if (init != 0) {
        memcpy(dst, init, size);
        t.flag = false;
    } else {
        memset(dst, 0, size);
    }
    pad3C = 0;
    pad40 = 0;
    pad44 = 0;
    unk4 = 9;
}
