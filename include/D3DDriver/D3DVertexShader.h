#pragma once
#include <windows.h>
#include <wchar.h>
#include <d3d9.h>
namespace ECMemory { void __cdecl operator_delete(void*) throw(); }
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

namespace D3DDriver { class D3DGraphicsDriver; class ShaderConstant; class ShaderParameter; }
namespace std { template<class T> class vector { public: vector(int); void _Tidy() throw(); ~vector() { _Tidy(); } int pad[4]; }; }
struct ID3DXBuffer : IUnknown { virtual void* __stdcall GetBufferPointer(); virtual unsigned long __stdcall GetBufferSize(); };
namespace General { class Token { public: virtual ~Token() {} }; }
namespace Graphics {
class Shader : public General::Token {};
class VertexShader : public Shader { public:
 VertexShader() { unk4=2; } virtual ~VertexShader() {} virtual void vf04();
 virtual void* GetParameterByName(const char*) = 0;
 virtual void SetParameterData(D3DDriver::ShaderParameter*, unsigned int, unsigned int) = 0;
 virtual void SetParameterBool(unsigned int,int)=0; virtual void SetParameterMatrix(int,int)=0;
 virtual void SetParameterVector(unsigned int,unsigned int)=0; virtual void SetParameterVector(unsigned int,int)=0;
 virtual void SetParameterScalar(unsigned int,unsigned int)=0; virtual bool IsValid() const=0;
 virtual void GetMemoryFootprint(void*)=0; virtual void vf2C()=0; int unk4;
}; }
namespace D3DDriver {
class D3DResetable { public: virtual ~D3DResetable(); virtual void ReleaseForReset(int); virtual void OnDeviceReset(IDirect3DDevice9*)=0; virtual void OnDeviceLost(int)=0; virtual void IsLost(); D3DResetable(D3DGraphicsDriver*); D3DGraphicsDriver* driver; bool lost; bool registered; char pad0A[2]; };
class D3DStateCache { public: int SetVertexShaderConstantF(unsigned int,const void*,unsigned int,int); int SetVertexShaderConstantI(unsigned int,const void*,unsigned int,int); int SetVertexShaderConstantB(unsigned int,const void*,unsigned int,int); };
class ShaderParameter { public: int pad0[7]; int kind; union { unsigned int startRegister; unsigned int unk20; }; union { unsigned int count; unsigned int unk24; }; void* PackData(unsigned int,unsigned int,unsigned int*); void* PackData(int,int,unsigned int*); };
class ShaderString { public:
 int unk0; union { char buf[16]; char* ptr; }; unsigned size; unsigned capacity;
 ShaderString() { capacity=15; size=0; buf[0]=0; }
 ~ShaderString() throw() { if (capacity>=16) { void* p = ptr; ECMemory::operator_delete(p); } capacity=15; size=0; *(volatile char*)buf=0; }
 std::string& assign(const std::string& s, unsigned int a, unsigned int b) { return ((std::string*)this)->assign(s,a,b); }
 const char* c_str() const { return capacity>=16 ? ptr : buf; }
};
class D3DVertexShader : public Graphics::VertexShader, private D3DResetable { public:
 D3DVertexShader(const std::wstring&,const std::wstring&,const std::wstring&,IDirect3DDevice9*,D3DGraphicsDriver*);
 D3DVertexShader(const unsigned long*,IDirect3DDevice9*,D3DGraphicsDriver*);
 virtual ~D3DVertexShader(); virtual void* GetParameterByName(const char*); virtual void SetParameterData(ShaderParameter*,unsigned int,unsigned int);
 virtual void SetParameterBool(unsigned int,int); virtual void SetParameterMatrix(int,int); virtual void SetParameterVector(unsigned int,unsigned int); virtual void SetParameterVector(unsigned int,int); virtual void SetParameterScalar(unsigned int,unsigned int); virtual bool IsValid() const; virtual void GetMemoryFootprint(void*); virtual void vf2C(); virtual void OnDeviceReset(IDirect3DDevice9*); virtual void OnDeviceLost(int);
 void SetFloatConstant(ShaderParameter*,unsigned int,unsigned int); void SetIntConstant(ShaderParameter*,unsigned int,unsigned int); void SetBoolConstant(ShaderParameter*,int,int);
 void SetFloatConstant(unsigned int,unsigned int,unsigned int); void SetBoolConstant(unsigned int,const int*,unsigned int); void SetFloatConstant(unsigned int,unsigned int,int); void SetFloatConstant(int,int,int);
 ID3DXBuffer* unk14; IDirect3DVertexShader9* shader; bool unk1C; IDirect3DDevice9* device; union { D3DStateCache* unk24; D3DStateCache* stateCache; }; std::vector<ShaderParameter> params; ShaderString unk38; ShaderString unk54; bool unk70; void* bytecodeCopy; std::vector<ShaderConstant> constants;
}; }
