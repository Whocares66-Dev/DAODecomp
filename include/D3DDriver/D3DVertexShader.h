#pragma once
#include <windows.h>
#include <d3d9.h>
#include <string>
#include "D3DDriver/D3DResetable.h"
#include "D3DDriver/D3DStateCache.h"
#include "D3DDriver/ShaderArrayOperations.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "General/Token.h"

namespace D3DDriver
{
class D3DGraphicsDriver;
class ShaderConstant;
} // namespace D3DDriver

#ifndef __D3DX9CORE_H__
struct ID3DXBuffer : IUnknown
{
    virtual void *__stdcall GetBufferPointer();
    virtual unsigned long __stdcall GetBufferSize();
};
#endif

#include "Graphics/Shader.h"
namespace Graphics
{
class VertexShader : public Shader
{
  public:
    VertexShader()
    {
        unk4 = 2;
    }
    virtual ~VertexShader()
    {
    }
    virtual int vf04();
    virtual D3DDriver::ShaderParameter *GetParameterByName(const ECBase::PoolCharString &) = 0;
    virtual void SetParameterData(D3DDriver::ShaderParameter *, unsigned int, unsigned int) = 0;
    virtual void SetParameterBool(D3DDriver::ShaderParameter *, int) = 0;
    virtual void SetParameterMatrix(D3DDriver::ShaderParameter *, int) = 0;
    virtual void SetParameterVector(D3DDriver::ShaderParameter *, unsigned int) = 0;
    virtual void SetParameterVector2(D3DDriver::ShaderParameter *, int) = 0;
    virtual void SetParameterScalar(D3DDriver::ShaderParameter *, unsigned int) = 0;
    virtual bool IsValid() const = 0;
    virtual void GetMemoryFootprint(MemoryFootprintTally *) = 0;
    virtual ECBase::ECDynArray<D3DDriver::ShaderConstant> *GetConstants() = 0;
};
} // namespace Graphics

namespace D3DDriver
{
class D3DVertexShader : public Graphics::VertexShader, private D3DResetable
{
  public:
    D3DVertexShader(const ECBase::ECString &, const ECBase::ECString &, const ECBase::ECString &, IDirect3DDevice9 *,
                    D3DGraphicsDriver *);
    D3DVertexShader(const unsigned long *, IDirect3DDevice9 *, D3DGraphicsDriver *);
    virtual ~D3DVertexShader();
    virtual ShaderParameter *GetParameterByName(const ECBase::PoolCharString &);
    virtual void SetParameterData(ShaderParameter *, unsigned int, unsigned int);
    virtual void SetParameterBool(ShaderParameter *, int);
    virtual void SetParameterMatrix(ShaderParameter *, int);
    virtual void SetParameterVector(ShaderParameter *, unsigned int);
    virtual void SetParameterVector2(ShaderParameter *, int);
    virtual void SetParameterScalar(ShaderParameter *, unsigned int);
    virtual bool IsValid() const;
    virtual void GetMemoryFootprint(Graphics::MemoryFootprintTally *);
    virtual ECBase::ECDynArray<ShaderConstant> *GetConstants();
    virtual void OnDeviceReset(IDirect3DDevice9 *);
    virtual void OnDeviceLost(int);
    void SetFloatConstant(ShaderParameter *, unsigned int, unsigned int);
    void SetIntConstant(ShaderParameter *, unsigned int, unsigned int);
    void SetBoolConstant(ShaderParameter *, int, int);

    ID3DXBuffer *compiledBytecode;
    IDirect3DVertexShader9 *shader;
    bool unk1C;
    IDirect3DDevice9 *device;
    D3DStateCache *stateCache;
    ECBase::ECDynArray<ShaderParameter> params;
    ECBase::PoolCharString entryPoint;
    ECBase::PoolCharString shaderProfile;
    bool usesShaderSource;
    void *bytecodeCopy;
    ECBase::ECDynArray<ShaderConstant> constants;
};
} // namespace D3DDriver
