struct IDirect3DVertexDeclaration9 {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

namespace ECMemory {
    void operator_delete(void* p);
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace D3DDriver {
class D3DResetable {
public:
    virtual ~D3DResetable();
    virtual void ReleaseForReset();
    virtual void OnDeviceReset(void* device) = 0;
    virtual void OnDeviceLost(int unused) = 0;
    virtual void IsLost();
    int driver;
    bool lost;
    bool registered;
};

class D3DVertexDeclaration : public D3DResetable, public Graphics::IMemoryFootprint {
public:
    virtual ~D3DVertexDeclaration();
    virtual void OnDeviceReset(void* device);
    virtual void OnDeviceLost(int unused);
    virtual void CreateDeviceDeclaration(int* a, int* b);
    virtual void Bind(void* stateCache);
    virtual void GetMemoryFootprint(int* a, int* b);
    IDirect3DVertexDeclaration9* d3dDeclaration;
    void* elements;
};
}

// FUNCTION: 0x00879FE0
D3DDriver::D3DVertexDeclaration::~D3DVertexDeclaration()
{
    d3dDeclaration->Release();
    ECMemory::operator_delete(elements);
}
