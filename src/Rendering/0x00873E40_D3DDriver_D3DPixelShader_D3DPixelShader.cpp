#include <windows.h>
#include <string.h>
#include <d3d9.h>

void* __cdecl operator_new(unsigned int size);

namespace D3DDriver {
class D3DGraphicsDriver;
class ShaderParameter;
class ShaderConstant;
class ShaderConstantTable;
class D3DPixelShader;
}

namespace std {
template<class T> class vector {
public:
    vector(int);
    ~vector();
    int pad[4];
};
}

namespace D3DDriver {
class ShaderConstantTable {
public:
    static void ReadConstants(D3DGraphicsDriver* driver, std::vector<ShaderConstant>* constants);
    void ReadParameters(D3DGraphicsDriver* driver);
};

class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver* driver);
    virtual ~D3DResetable();
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset(int* target) = 0;
    virtual void OnDeviceLost(int unused) = 0;
    virtual void IsLost();
    int driver;        // +4
    bool lost;         // +8
    bool registered;   // +9
    char pad0[2];      // +0xa
    int unkC;          // +0xc
    IDirect3DPixelShader9* d3dResource; // +0x10
};
}

namespace Graphics {
class PixelShader {
public:
    PixelShader() : unk4(1) {}
    virtual ~PixelShader();
    virtual void vf04() = 0;
    virtual void GetParameterByName(int a);
    virtual void SetParameterData(int a);
    virtual void SetParameterBool(unsigned reg, bool value);
    virtual void SetParameterMatrix(int param1, int param2);
    virtual void SetParameterVector(unsigned int reg, float* data);
    virtual void SetParameterVector2(unsigned int reg, float* data);
    virtual void SetParameterScalar(int a, int b);
    virtual bool IsValid();
    virtual int GetParameterRegisterByName(char* name);
    virtual void GetMemoryFootprint(int* tally);
    virtual void GetConstants();
    int unk4;
};
}

namespace D3DDriver {
class D3DPixelShader : public Graphics::PixelShader, public D3DResetable {
public:
    D3DPixelShader(const void* bytecode, IDirect3DDevice9* dev, D3DGraphicsDriver* driver);
    virtual ~D3DPixelShader();
    virtual void vf04();
    virtual int GetParameterRegister(D3DPixelShader* param);
    virtual void vf38();
    virtual void GetParameterByName(int a);
    virtual void SetParameterData(int a);
    virtual void SetParameterBool(unsigned reg, bool value);
    virtual void SetParameterMatrix(int param1, int param2);
    virtual void SetParameterVector(unsigned int reg, float* data);
    virtual void SetParameterVector2(unsigned int reg, float* data);
    virtual void SetParameterScalar(int a, int b);
    virtual bool IsValid();
    virtual int GetParameterRegisterByName(char* name);
    virtual void GetMemoryFootprint(int* tally);
    virtual void GetConstants();
    virtual void OnDeviceReset(int* device);
    virtual void OnDeviceLost(int unused);

    bool unk1c;                              // +0x1c
    IDirect3DDevice9* device;                 // +0x20
    int deviceRef;                           // +0x24
    std::vector<ShaderParameter> parameters; // +0x28
    int pad38[1];                            // +0x38
    struct WStrRaw { char buf[16]; int len; int cap; WStrRaw() { cap=15; len=0; buf[0]=0; } ~WStrRaw(); };
    WStrRaw str3c;                              // +0x3c
    int pad54;
    WStrRaw str58;
    int pad70;
    WStrRaw str74;
    bool unk8c;                              // +0x8c
    void* bytecodeCopy;                      // +0x90
    std::vector<ShaderConstant> constants;   // +0x94
};
}

extern "C" long __stdcall D3DXGetShaderConstantTable(const unsigned long* f, void** t);

// FUNCTION: 0x00873E40
D3DDriver::D3DPixelShader::D3DPixelShader(const void* bytecode, IDirect3DDevice9* dev, D3DGraphicsDriver* driver)
    : D3DResetable(driver), deviceRef((int)driver + 0x1ac), parameters(0), unk8c(false), constants(0)
{
    device = dev;
    d3dResource = 0;
    unkC = 0;
    unk1c = false;
    bytecodeCopy = 0;

    dev->CreatePixelShader((const DWORD*)bytecode, &d3dResource);

    unsigned int size;
    void* table;
    D3DXGetShaderConstantTable((const unsigned long*)bytecode, &table);
    ShaderConstantTable::ReadConstants((D3DGraphicsDriver*)table, &constants);
    ((ShaderConstantTable*)&parameters)->ReadParameters((D3DGraphicsDriver*)table);
    ((IUnknown*)table)->Release();

    d3dResource->GetFunction(0, &size);

    void* copy = operator_new(size);
    memcpy(copy, bytecode, size);
    bytecodeCopy = copy;
}
