#pragma once
#include "D3DDriver/D3DResetable.h"
#include "General/Token.h"
#include <windows.h>
#include <string.h>
#include <string>
#include <d3d9.h>
void operator delete(void *) throw();
#include "D3DStateCache.h"
#include "D3DDriver/ShaderArrayOperations.h"
#include "D3DDriver/ShaderConstantTable.h"
#include "ECBase/ECString.h"

struct ID3DXBuffer;
namespace D3DDriver
{
class D3DGraphicsDriver;
class ShaderConstant;
class D3DStateCache;

} // namespace D3DDriver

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
    virtual int vf04();
    virtual D3DDriver::ShaderParameter *GetParameterByName(const ECBase::PoolCharString &) = 0;
    virtual void SetParameterData(D3DDriver::ShaderParameter *, const void *, unsigned int) = 0;
    virtual void SetParameterBool(D3DDriver::ShaderParameter *, bool) = 0;
    virtual void SetParameterMatrix(D3DDriver::ShaderParameter *, int) = 0;
    virtual void SetParameterVector(D3DDriver::ShaderParameter *, const float *) = 0;
    virtual void SetParameterVector2(D3DDriver::ShaderParameter *, float *) = 0;
    virtual void SetParameterScalar(D3DDriver::ShaderParameter *, int) = 0;
    virtual bool IsValid() = 0;
    virtual int GetParameterRegisterByName(const ECBase::PoolCharString &) = 0;
    virtual void GetMemoryFootprint(MemoryFootprintTally *) = 0;
    virtual int *GetConstants() = 0;
};
} // namespace Graphics
namespace D3DDriver
{
class D3DPixelShader : public Graphics::PixelShader, private D3DResetable
{
  public:
    D3DPixelShader(const ECBase::ECString &, const ECBase::ECString &, const ECBase::ECString &, IDirect3DDevice9 *,
                   D3DGraphicsDriver *);
    D3DPixelShader(const void *, IDirect3DDevice9 *, D3DGraphicsDriver *);
    virtual ~D3DPixelShader();
    virtual int vf04();
    virtual ShaderParameter *GetParameterByName(const ECBase::PoolCharString &);
    virtual void SetParameterData(ShaderParameter *, const void *, unsigned int);
    virtual void SetParameterBool(ShaderParameter *, bool);
    virtual void SetParameterMatrix(ShaderParameter *, int);
    virtual void SetParameterVector(ShaderParameter *, const float *);
    virtual void SetParameterVector2(ShaderParameter *, float *);
    virtual void SetParameterScalar(ShaderParameter *, int);
    virtual bool IsValid();
    virtual int GetParameterRegisterByName(const ECBase::PoolCharString &);
    virtual void GetMemoryFootprint(Graphics::MemoryFootprintTally *);
    virtual int *GetConstants();
    virtual int GetParameterRegister(const D3DPixelShader *);
    virtual IDirect3DPixelShader9 *GetD3DPixelShader(); // slot 14, 0x0096BDF0
    virtual void OnDeviceReset(IDirect3DDevice9 *);
    virtual void OnDeviceLost(int);
    void SetBoolConstant(ShaderParameter *, const void *, unsigned);
    void SetFloatConstant(ShaderParameter *, unsigned, unsigned);
    void SetIntConstant(ShaderParameter *, unsigned, unsigned);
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
