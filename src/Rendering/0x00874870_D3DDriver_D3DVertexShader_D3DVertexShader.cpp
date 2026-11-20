#include <windows.h>

namespace std {
template<class T> class vector {
public:
    vector(int);
    ~vector();
    int pad[4];
};
}

#include <d3d9.h>

class ID3DXConstantTable {
public:
    virtual long __stdcall QueryInterface(void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

long __stdcall D3DXGetShaderConstantTable(const unsigned long* function, ID3DXConstantTable** table);
void* operator_new(unsigned int size);
void* __cdecl memcpy(void* dst, const void* src, size_t count);

namespace std { class string {
public:
    int unk0; char buf[16]; unsigned size; unsigned capacity;
    string() { capacity = 15; size = 0; buf[0] = 0; }
    ~string();
}; }

namespace D3DDriver {

class D3DGraphicsDriver;
class D3DStateCache;
class ShaderParameter;
class ShaderConstant;

class ShaderConstantTable {
public:
    static void __cdecl ReadConstants(ID3DXConstantTable* table, std::vector<ShaderConstant>* constants);
    void ReadParameters(ID3DXConstantTable* table);
};

class D3DResetable {
public:
    virtual ~D3DResetable();
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset(IDirect3DDevice9* target) = 0;
    virtual void OnDeviceLost(int unused) = 0;
    virtual void IsLost();
    D3DResetable(D3DGraphicsDriver* driver);
    D3DGraphicsDriver* driver;   // +0x4
    bool lost;                   // +0x8
    bool registered;             // +0x9
    char pad0A[2];
};

}

namespace Graphics {
class Shader {
public:
};
class VertexShader : public Graphics::Shader {
public:
    VertexShader() { unk4 = 2; }
    virtual ~VertexShader();
    virtual void vf04();
    virtual void GetParameterByName() = 0;
    virtual void SetParameterData() = 0;
    virtual void SetParameterBool(unsigned int reg, int value) = 0;
    virtual void SetParameterMatrix(int a, int b) = 0;
    virtual void SetParameterVector(unsigned int a, unsigned int b) = 0;
    virtual void SetParameterVector(unsigned int a, int b) = 0;
    virtual void SetParameterScalar(unsigned int reg, unsigned int value) = 0;
    virtual bool IsValid() = 0;
    virtual void GetMemoryFootprint(void* tally) = 0;
    virtual void vf2C() = 0;
    int unk4;
};
}

namespace D3DDriver {

class D3DStateCache {
public:
};



class D3DVertexShader : public Graphics::VertexShader, public D3DDriver::D3DResetable {
public:
    D3DVertexShader(const unsigned long* bytecode, IDirect3DDevice9* device, D3DGraphicsDriver* driver);
    virtual ~D3DVertexShader();
    virtual void GetParameterByName();
    virtual void SetParameterData();
    virtual void SetParameterBool(unsigned int, int);
    virtual void SetParameterMatrix(int, int);
    virtual void SetParameterVector(unsigned int, unsigned int);
    virtual void SetParameterVector(unsigned int, int);
    virtual void SetParameterScalar(unsigned int, unsigned int);
    virtual bool IsValid();
    virtual void GetMemoryFootprint(void*);
    virtual void vf2C();
    virtual void OnDeviceReset(IDirect3DDevice9*);
    virtual void OnDeviceLost(int);
    int unk14;
    IDirect3DVertexShader9* shader;   // +0x18
    bool unk1C;                       // +0x1C
    IDirect3DDevice9* device;         // +0x20
    D3DStateCache* unk24;             // +0x24
    std::vector<ShaderParameter> params;  // +0x28
    std::string unk38;
    std::string unk54;
    bool unk70;                       // +0x70
    char pad71[3];
    void* bytecodeCopy;               // +0x74
    std::vector<ShaderConstant> constants;  // +0x78
};

}

// FUNCTION: 0x00874870
D3DDriver::D3DVertexShader::D3DVertexShader(const unsigned long* bytecode, IDirect3DDevice9* dev, D3DGraphicsDriver* drv)
    : D3DResetable(drv), unk24((D3DStateCache*)((char*)drv + 0x1ac)), params(0), unk70(false), constants(0)
{
    device = dev;
    shader = 0;
    unk14 = 0;
    unk1C = false;
    dev->CreateVertexShader(bytecode, &shader);
    ID3DXConstantTable* table;
    D3DXGetShaderConstantTable(bytecode, &table);
    ShaderConstantTable::ReadConstants(table, &constants);
    ((ShaderConstantTable*)&params)->ReadParameters(table);
    (table)->Release();
    unsigned int size;
    shader->GetFunction(0, &size);
    void* dst = operator_new(size);
    memcpy(dst, bytecode, size);
    bytecodeCopy = dst;
}
