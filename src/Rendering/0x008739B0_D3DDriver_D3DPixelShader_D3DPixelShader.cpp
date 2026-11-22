#include <windows.h>
#include <string.h>
#include <string>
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
    D3DPixelShader(const std::wstring& file, const std::wstring& entry, const std::wstring& profile, IDirect3DDevice9* dev, D3DGraphicsDriver* driver);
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
    std::string str3c;
    std::string str58;
    std::string str74;
    bool unk8c;                              // +0x8c
    void* bytecodeCopy;                      // +0x90
    std::vector<ShaderConstant> constants;   // +0x94
};
}

class ID3DXBuffer : public IUnknown { public: virtual void* __stdcall GetBufferPointer() = 0; virtual DWORD __stdcall GetBufferSize() = 0; };
extern "C" long __stdcall D3DXCompileShaderFromFileW(const wchar_t*, const void*, void*, const char*, const char*, DWORD, ID3DXBuffer**, ID3DXBuffer**, IUnknown**);

// FUNCTION: 0x008739B0
D3DDriver::D3DPixelShader::D3DPixelShader(const std::wstring& file, const std::wstring& entry, const std::wstring& profile, IDirect3DDevice9* dev, D3DGraphicsDriver* driver)
    : D3DResetable(driver), deviceRef((int)driver + 0x1ac), parameters(0), unk8c(true), constants(0)
{
    bytecodeCopy = 0;
    d3dResource = 0;
    unkC = 0;
    unk1c = false;
    device = dev;
    std::wstring e(entry.c_str());
    std::wstring p(profile.c_str());
    str58 = std::string(e.begin(), e.end());
    str74 = std::string(p.begin(), p.end());
    ID3DXBuffer* errors;
    IUnknown* table;
    D3DXCompileShaderFromFileW(file.c_str(), 0, 0, str58.c_str(), str74.c_str(), 1, (ID3DXBuffer**)&unkC, &errors, &table);
    if (errors) errors->Release();
    ((ShaderConstantTable*)&parameters)->ReadParameters((D3DGraphicsDriver*)table);
    table->Release();
    dev->CreatePixelShader((DWORD*)((ID3DXBuffer*)unkC)->GetBufferPointer(), (IDirect3DPixelShader9**)&d3dResource);
}
