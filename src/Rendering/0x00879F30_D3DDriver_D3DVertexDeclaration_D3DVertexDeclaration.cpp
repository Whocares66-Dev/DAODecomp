namespace Graphics {

class IMemoryFootprint {
public:
    IMemoryFootprint() {}
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

}

namespace D3DDriver {

class D3DResetable {
public:
    D3DResetable(void* driver);
    virtual ~D3DResetable() {}
    virtual void ReleaseForReset();
    virtual void OnDeviceReset() = 0;
    virtual void OnDeviceLost() = 0;
    virtual void IsLost();
    void* driver;
    bool lost;
    bool registered;
};

class D3DVertexDeclaration : public D3DResetable, public Graphics::IMemoryFootprint {
public:
    D3DVertexDeclaration(int* a, int* b, void* c);
    virtual void CreateDeviceDeclaration(int* a, int* b);
    virtual void Bind(void* stateCache);
    virtual ~D3DVertexDeclaration();
    virtual void OnDeviceReset();
    virtual void OnDeviceLost();
    virtual void GetMemoryFootprint(int* a, int* b);
    void* d3dDeclaration;
    void* elements;
};

}

// FUNCTION: 0x00879F30
D3DDriver::D3DVertexDeclaration::D3DVertexDeclaration(int* param_1, int* param_2, void* param_3)
    : D3DResetable(param_3), Graphics::IMemoryFootprint()
{
    CreateDeviceDeclaration(param_1, param_2);
}
