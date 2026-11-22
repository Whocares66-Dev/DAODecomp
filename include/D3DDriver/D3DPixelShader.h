#pragma once
#include <windows.h>
#include <string.h>
#include <string>
#include <d3d9.h>
void operator delete(void*) throw();
namespace std { template<class T> class vector { public: vector(int); void _Tidy() throw(); ~vector() { _Tidy(); } int pad[4]; }; }
namespace D3DDriver {
class D3DGraphicsDriver; class ShaderConstant; class D3DStateCache;
class ShaderParameter { public: int pad0[7]; union { int unk1C; int kind; int type; }; union { unsigned int startRegister; unsigned int unk20; }; union { unsigned int count; unsigned int unk24; }; void* PackData(unsigned int, unsigned int, unsigned int*); };
class ShaderConstantTable { public: void* FindParameterByName(const char*); static void ReadConstants(D3DGraphicsDriver*, std::vector<ShaderConstant>*); void ReadParameters(D3DGraphicsDriver*); };
class D3DResetable { public: D3DResetable(D3DGraphicsDriver*); virtual ~D3DResetable(); virtual void ReleaseForReset(int); virtual void OnDeviceReset(int*) = 0; virtual void OnDeviceLost(int) = 0; virtual void IsLost(); int driver; bool lost; bool registered; char pad0[2]; int unkC; IDirect3DPixelShader9* d3dResource; };
}
namespace General { class Token { public: virtual ~Token() {} int unk4; }; }
namespace Graphics { class Shader : public General::Token { public: virtual ~Shader() {} virtual void vf04() = 0; }; class PixelShader : public Shader { public: PixelShader() { unk4 = 1; } virtual ~PixelShader() {} virtual void vf04(); virtual void* GetParameterByName(const char*); virtual void SetParameterData(D3DDriver::ShaderParameter*, const void*, unsigned int); virtual void SetParameterBool(unsigned, bool); virtual void SetParameterMatrix(int,int); virtual void SetParameterVector(unsigned, const float*); virtual void SetParameterVector2(unsigned, float*); virtual void SetParameterScalar(int,int); virtual bool IsValid(); virtual int GetParameterRegisterByName(const char*); virtual void GetMemoryFootprint(int*); virtual int* GetConstants(); }; }
namespace D3DDriver {
class WStrRaw { public: char buf[16]; int len; unsigned cap; int extra; WStrRaw() : cap(15), len(0) { buf[0]=0; } ~WStrRaw() { if (cap >= 16) operator delete(*(void**)buf); cap=15; len=0; *(volatile char*)buf=0; } WStrRaw& operator=(const std::string& s) { *(std::string*)this = s; return *this; } const char* c_str() const { return ((const std::string*)this)->c_str(); } };
class D3DPixelShader : public Graphics::PixelShader, private D3DResetable { public:
 D3DPixelShader(const std::wstring&,const std::wstring&,const std::wstring&,IDirect3DDevice9*,D3DGraphicsDriver*); D3DPixelShader(const void*,IDirect3DDevice9*,D3DGraphicsDriver*);
 virtual ~D3DPixelShader(); virtual void vf04(); virtual void* GetParameterByName(const char*); virtual void SetParameterData(ShaderParameter*,const void*,unsigned int); virtual void SetParameterBool(unsigned,bool); virtual void SetParameterMatrix(int,int); virtual void SetParameterVector(unsigned,const float*); virtual void SetParameterVector2(unsigned,float*); virtual void SetParameterScalar(int,int); virtual bool IsValid(); virtual int GetParameterRegisterByName(const char*); virtual void GetMemoryFootprint(int*); virtual int* GetConstants(); virtual int GetParameterRegister(const D3DPixelShader*); virtual void vf38(); virtual void OnDeviceReset(int*); virtual void OnDeviceLost(int);
 void SetBoolConstant(ShaderParameter*,const void*,unsigned); void SetBoolConstant(unsigned,const bool*,int); void SetFloatConstant(ShaderParameter*,unsigned,unsigned); void SetIntConstant(ShaderParameter*,unsigned,unsigned); void SetFloatConstant(int,int,int); void SetFloatConstant(unsigned,const float*,unsigned);
 bool unk1c; IDirect3DDevice9* device; int deviceRef; std::vector<ShaderParameter> parameters; std::string str3c, str58, str74; bool unk8c; void* bytecodeCopy; std::vector<ShaderConstant> constants;
}; }

