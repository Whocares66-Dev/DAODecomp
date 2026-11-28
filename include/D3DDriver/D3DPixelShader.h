#pragma once
#include "D3DDriver/D3DResetable.h"
#include "General/Token.h"
#include <windows.h>
#include <string.h>
#include <string>
#include <d3d9.h>
void operator delete(void *) throw();
#include "D3DStateCache.h"
#include "D3DDriver/ShaderParameter.h"
#include "D3DDriver/ShaderConstantTable.h"
#include "ECBase/ECString.h"

struct ID3DXBuffer;
namespace D3DDriver
{
class D3DGraphicsDriver;
class ShaderConstant;
class D3DStateCache;

} // namespace D3DDriver

// ShaderConstant (0x2C bytes, no header yet): its array's members the exe keeps
// out of line
template <> ECBase::ECDynArray<D3DDriver::ShaderConstant>::ECDynArray(unsigned int count); // 0x00873160
// The exe's destructors call the arrays' _Tidy directly (nothrow): ECDynArray's
// destructor is the inlined _Tidy.
namespace std
{
template <> void vector<D3DDriver::ShaderConstant>::_Tidy() throw();
} // namespace std
template <> inline ECBase::ECDynArray<D3DDriver::ShaderConstant>::~ECDynArray()
{
}
namespace std
{
template <> void vector<D3DDriver::ShaderParameter>::_Tidy() throw();
} // namespace std
template <> inline ECBase::ECDynArray<D3DDriver::ShaderParameter>::~ECDynArray()
{
}

#include "Graphics/Shader.h"
namespace Graphics
{
class PixelShader : public Shader
{
  public:
    PixelShader()
    {
        unk4 = 1;
    }
    virtual ~PixelShader()
    {
    }
    virtual void vf04();
    virtual void *GetParameterByName(const char *);
    virtual void SetParameterData(D3DDriver::ShaderParameter *, const void *, unsigned int);
    virtual void SetParameterBool(unsigned, bool);
    virtual void SetParameterMatrix(int, int);
    virtual void SetParameterVector(unsigned, const float *);
    virtual void SetParameterVector2(unsigned, float *);
    virtual void SetParameterScalar(int, int);
    virtual bool IsValid();
    virtual int GetParameterRegisterByName(const std::string &);
    virtual void GetMemoryFootprint(int *);
    virtual int *GetConstants();
};
} // namespace Graphics
namespace D3DDriver
{
class WStrRaw
{
  public:
    char buf[16];
    int len;
    unsigned cap;
    int extra;
    WStrRaw() : cap(15), len(0)
    {
        buf[0] = 0;
    }
    ~WStrRaw()
    {
        if (cap >= 16)
            operator delete(*(void **)buf);
        cap = 15;
        len = 0;
        *(volatile char *)buf = 0;
    }
    WStrRaw &operator=(const std::string &s)
    {
        *(std::string *)this = s;
        return *this;
    }
    const char *c_str() const
    {
        return ((const std::string *)this)->c_str();
    }
};
class D3DPixelShader : public Graphics::PixelShader, private D3DResetable
{
  public:
    D3DPixelShader(const std::wstring &, const std::wstring &, const std::wstring &, IDirect3DDevice9 *,
                   D3DGraphicsDriver *);
    D3DPixelShader(const void *, IDirect3DDevice9 *, D3DGraphicsDriver *);
    virtual ~D3DPixelShader();
    virtual void vf04();
    virtual void *GetParameterByName(const char *);
    virtual void SetParameterData(ShaderParameter *, const void *, unsigned int);
    virtual void SetParameterBool(unsigned, bool);
    virtual void SetParameterMatrix(int, int);
    virtual void SetParameterVector(unsigned, const float *);
    virtual void SetParameterVector2(unsigned, float *);
    virtual void SetParameterScalar(int, int);
    virtual bool IsValid();
    virtual int GetParameterRegisterByName(const std::string &);
    virtual void GetMemoryFootprint(int *);
    virtual int *GetConstants();
    virtual int GetParameterRegister(const D3DPixelShader *);
    virtual IDirect3DPixelShader9 *GetD3DPixelShader(); // slot 14, 0x0096BDF0
    virtual void OnDeviceReset(IDirect3DDevice9 *);
    virtual void OnDeviceLost(int);
    void SetBoolConstant(ShaderParameter *, const void *, unsigned);
    void SetBoolConstant(unsigned, const bool *, int);
    void SetFloatConstant(ShaderParameter *, unsigned, unsigned);
    void SetIntConstant(ShaderParameter *, unsigned, unsigned);
    void SetFloatConstant(int, int, int);
    void SetFloatConstant(unsigned, const float *, unsigned);
    ID3DXBuffer *compiledCode;
    IDirect3DPixelShader9 *d3dResource;
    bool unk1c;
    IDirect3DDevice9 *device;
    int deviceRef;
    ECBase::ECDynArray<ShaderParameter> parameters;
    ECBase::PoolCharString str3c, entryPoint, shaderProfile;
    bool compiledFromSource;
    void *bytecodeCopy;
    ECBase::ECDynArray<ShaderConstant> constants;
};
} // namespace D3DDriver
