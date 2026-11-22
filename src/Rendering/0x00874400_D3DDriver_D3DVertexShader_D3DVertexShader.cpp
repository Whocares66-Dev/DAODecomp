#include <windows.h>
#include <wchar.h>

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

void __cdecl operator delete(void*) throw();
void __cdecl _invalid_parameter_noinfo();
namespace std { struct input_iterator_tag {};
struct forward_iterator_tag : input_iterator_tag {};
struct bidirectional_iterator_tag : forward_iterator_tag {};
struct random_access_iterator_tag : bidirectional_iterator_tag {};
template<class It> __forceinline random_access_iterator_tag _Iter_cat(const It&) { random_access_iterator_tag t; return t; } class string {
public:
    int unk0; union { char buf[16]; char* ptr; }; unsigned size; unsigned capacity;
    string() { capacity = 15; size = 0; buf[0] = 0; }
    ~string() { if (capacity >= 16) operator delete(*(void**)buf); capacity=15; size=0; buf[0]=0; }
    template<class It> string(It first, It last) {
        capacity=15; size=0; buf[0]=0;
        _Construct(first, last, _Iter_cat(first));
    }
    template<class It> void _Construct(It, It, forward_iterator_tag);
    string& operator=(const string& s) { return assign(s, 0, -1); }
    string& assign(const string&, unsigned int, unsigned int);
    const char* c_str() const { if (capacity >= 16) return *(char* const*)buf; return buf; }
}; }

namespace std {
class wstring {
public:
    int unk0; wchar_t buf[8]; unsigned size; unsigned capacity;
    wstring(const wchar_t* s) { capacity=7; size=0; buf[0]=0; assign(s, (unsigned)wcslen(s)); }
    ~wstring() { if (capacity >= 8) operator delete(*(wchar_t**)buf); capacity=7; size=0; buf[0]=0; }
    wstring& assign(const wchar_t*, unsigned);
    const wchar_t* c_str() const { if (capacity >= 8) return *(wchar_t* const*)buf; return buf; }
    struct const_iterator {
        const wstring* owner; const wchar_t* ptr;
        const_iterator(const wchar_t* p, const wstring* s) {
            if (!(s != 0 && p != 0 && s->c_str() <= p && p <= s->c_str()+s->size))
                _invalid_parameter_noinfo();
            owner=s; ptr=p;
        }
    };
    const_iterator begin() const { return const_iterator(c_str(), this); }
    const_iterator end() const { return const_iterator(c_str()+size, this); }
};
}
void make_string(std::string*, std::wstring::const_iterator, std::wstring::const_iterator);
struct ID3DXBuffer : IUnknown { virtual void* __stdcall GetBufferPointer(); virtual unsigned long __stdcall GetBufferSize(); };
long __stdcall D3DXCompileShaderFromFileW(const wchar_t*, const void*, void*, const char*, const char*, unsigned long, ID3DXBuffer**, ID3DXBuffer**, ID3DXConstantTable**);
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
    D3DVertexShader(const std::wstring& file, const std::wstring& entry, const std::wstring& profile, IDirect3DDevice9* device, D3DGraphicsDriver* driver);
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
    ID3DXBuffer* unk14;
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

// FUNCTION: 0x00874400
D3DDriver::D3DVertexShader::D3DVertexShader(const std::wstring& file, const std::wstring& entry, const std::wstring& profile, IDirect3DDevice9* dev, D3DGraphicsDriver* drv)
    : D3DResetable(drv), unk24((D3DStateCache*)((char*)drv + 0x1ac)), params(0), unk70(true), constants(0)
{
    bytecodeCopy = 0; shader = 0; unk14 = 0; unk1C = false; device = dev;
    std::wstring e(entry.c_str());
    std::wstring p(profile.c_str());
    { std::string tmp(e.begin(), e.end()); unk38.assign(tmp, 0, -1); }
    { std::string tmp(p.begin(), p.end()); unk54.assign(tmp, 0, -1); }
    ID3DXConstantTable* table;
    ID3DXBuffer* errors;
    D3DXCompileShaderFromFileW(file.c_str(), 0, 0, unk38.c_str(), unk54.c_str(), 1, &unk14, &errors, &table);
    if (errors) errors->Release();
    ((ShaderConstantTable*)&params)->ReadParameters(table);
    table->Release();
    dev->CreateVertexShader((const unsigned long*)unk14->GetBufferPointer(), &shader);
    bytecodeCopy = 0;
}
