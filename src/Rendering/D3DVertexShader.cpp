// The original translation unit of the object 0x008740D0..0x008749D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include <d3dx9shader.h>
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DVertexShader.h"
#include "D3DDriver/ShaderConstantTable.h"
#include <string.h>

// The exe expands the destructor inside the unit's loops over ShaderParameter ranges.
inline D3DDriver::ShaderParameter::~ShaderParameter()
{
}

template __declspec(noinline) void std::vector<D3DDriver::ShaderConstant>::_Tidy();

template __declspec(noinline) void std::_Destroy_range<D3DDriver::ShaderParameter,
                                                       std::allocator<D3DDriver::ShaderParameter> >(
    D3DDriver::ShaderParameter *, D3DDriver::ShaderParameter *, std::allocator<D3DDriver::ShaderParameter> &,
    std::_Nonscalar_ptr_iterator_tag);

template __declspec(noinline) void std::vector<D3DDriver::ShaderParameter>::_Tidy();

#include "D3DDriver/D3DTextureMixIn.h"
#include "D3DDriver/D3DPixelShader.h"
#include "Graphics/Shader.h"

static __forceinline D3DDriver::ShaderConstantTable *ParameterTable(
    ECBase::ECDynArray<D3DDriver::ShaderParameter> &params)
{
    return reinterpret_cast<D3DDriver::ShaderConstantTable *>(&params);
}

// From src/Rendering/0x008740A0_Graphics_Shader_GetParameterByName.cpp
// FUNCTION: 0x008740A0
void *Graphics::Shader::GetParameterByName(const std::string &name)
{
    D3DDriver::D3DPixelShader *self = static_cast<D3DDriver::D3DPixelShader *>(this);
    return ParameterTable(self->parameters)->FindParameterByName(name);
}

// From src/Rendering/0x008740B0_Graphics_Shader_IsValid.cpp
// FUNCTION: 0x008740B0
bool Graphics::Shader::IsValid() const
{
    const D3DDriver::D3DPixelShader *self = static_cast<const D3DDriver::D3DPixelShader *>(this);
    if (*reinterpret_cast<const bool *>((const char *)this + 0x10) != 0)
    {
        return false;
    }
    return self->d3dResource != 0 ? true : false;
}

// From src/Rendering/0x008740D0_D3DDriver_D3DVertexShader_OnDeviceReset.cpp
// FUNCTION: 0x008740D0
void D3DDriver::D3DVertexShader::OnDeviceReset(IDirect3DDevice9 *device)
{
    if (lost != 0)
    {
        lost = 0;
        this->device = device;
        device->CreateVertexShader((const unsigned long *)bytecodeCopy, &shader);
    }
}

// From src/Rendering/0x00874100_D3DDriver_D3DVertexShader_SetFloatConstant.cpp
// FUNCTION: 0x00874100
void D3DDriver::D3DVertexShader::SetFloatConstant(ShaderParameter *param, unsigned int a, unsigned int b)
{
    if (param)
    {
        unsigned int n = 0;
        void *data = param->PackData(a, b, &n);
        unsigned int count = param->registerCount;
        if (n < count)
        {
            count = n;
        }
        stateCache->SetVertexShaderConstantF(param->registerIndex, data, count, 0);
    }
}

// From src/Rendering/0x00874150_D3DDriver_D3DVertexShader_SetIntConstant.cpp
// FUNCTION: 0x00874150
void D3DDriver::D3DVertexShader::SetIntConstant(ShaderParameter *param, unsigned int a, unsigned int b)
{
    if (param != 0)
    {
        unsigned int count = 0;
        void *data = param->PackData(a, b, &count);
        unsigned int n = param->registerCount;
        if (count < n)
        {
            n = count;
        }
        stateCache->SetVertexShaderConstantI(param->registerIndex, data, n, 0);
    }
}

// From src/Rendering/0x008741A0_D3DDriver_D3DVertexShader_SetBoolConstant.cpp
// FUNCTION: 0x008741A0
void D3DDriver::D3DVertexShader::SetBoolConstant(ShaderParameter *param, int a, int b)
{
    if (param != 0)
    {
        unsigned int n = 0;
        void *data = param->PackData(a, b, &n);
        unsigned int count = param->registerCount;
        if (n < count)
        {
            count = n;
        }
        stateCache->SetVertexShaderConstantB(param->registerIndex, data, count, 0);
    }
}

// From
// src/Rendering/0x008741F0_D3DDriver_D3DVertexShader_SetParameterScalar.cpp
// FUNCTION: 0x008741F0
void D3DDriver::D3DVertexShader::SetParameterScalar(unsigned int reg, unsigned int value)
{
    SetFloatConstant(reinterpret_cast<ShaderParameter *>(reg), value, 4u);
}

// From src/Rendering/0x00874210_D3DDriver_D3DVertexShader_SetParameterBool.cpp
// FUNCTION: 0x00874210
void D3DDriver::D3DVertexShader::SetParameterBool(unsigned int reg, int value)
{
    SetBoolConstant(reinterpret_cast<ShaderParameter *>(reg), reinterpret_cast<int>(&value), 1);
}

// From src/Rendering/0x00874230_D3DDriver_D3DVertexShader_SetParameterData.cpp
// FUNCTION: 0x00874230
void D3DDriver::D3DVertexShader::SetParameterData(ShaderParameter *param, unsigned int a, unsigned int b)
{
    if (param != 0 && a != 0)
    {
        switch (param->kind)
        {
        case 1:
            SetFloatConstant(param, a, b);
            return;
        case 2:
            SetIntConstant(param, a, b);
            return;
        case 3:
            SetBoolConstant(param, a, b);
            return;
        }
    }
}

// From
// src/Rendering/0x00874290_D3DDriver_D3DVertexShader_SetParameterVector.cpp
// FUNCTION: 0x00874290
void D3DDriver::D3DVertexShader::SetParameterVector(unsigned int a, unsigned int b)
{
    SetFloatConstant(reinterpret_cast<ShaderParameter *>(a), b, 0x10u);
}

// From
// src/Rendering/0x008742B0_D3DDriver_D3DVertexShader_SetParameterMatrix.cpp
// FUNCTION: 0x008742B0
void D3DDriver::D3DVertexShader::SetParameterMatrix(int a, int b)
{
    SetFloatConstant(reinterpret_cast<ShaderParameter *>(a), static_cast<unsigned int>(b), 0x40u);
}

// From src/Rendering/0x008742D0_D3DDriver_D3DVertexShader_D3DVertexShader.cpp
// FUNCTION: 0x008742D0
D3DDriver::D3DVertexShader::~D3DVertexShader()
{
    if (compiledBytecode != 0)
    {
        while (compiledBytecode->Release() > 0)
        {
        }
    }
    if (shader != 0)
    {
        while (shader->Release() > 0)
        {
        }
    }
    if (bytecodeCopy != 0)
    {
        ::operator delete(bytecodeCopy);
        bytecodeCopy = 0;
    }
}

// From src/Rendering/0x00874400_D3DDriver_D3DVertexShader_D3DVertexShader.cpp
// FUNCTION: 0x00874400
D3DDriver::D3DVertexShader::D3DVertexShader(const ECBase::ECString &file, const ECBase::ECString &entry,
                                            const ECBase::ECString &profile, IDirect3DDevice9 *dev,
                                            D3DGraphicsDriver *drv)
    : D3DResetable(drv), stateCache(&drv->stateCache), params(0), usesShaderSource(true), constants(0)
{
    bytecodeCopy = 0;
    shader = 0;
    compiledBytecode = 0;
    unk1C = false;
    device = dev;
    ECBase::PoolString e(entry.c_str());
    ECBase::PoolString p(profile.c_str());
    entryPoint = ECBase::PoolCharString(e.begin(), e.end());
    shaderProfile = ECBase::PoolCharString(p.begin(), p.end());
    ID3DXConstantTable *table;
    ID3DXBuffer *errors;
    D3DXCompileShaderFromFileW(file.c_str(), 0, 0, entryPoint.c_str(), shaderProfile.c_str(), 1, &compiledBytecode,
                               &errors, &table);
    if (errors)
        errors->Release();
    reinterpret_cast<ShaderConstantTable *>(&params)->ReadParameters(table);
    table->Release();
    dev->CreateVertexShader((const unsigned long *)compiledBytecode->GetBufferPointer(), &shader);
    bytecodeCopy = 0;
}

// From src/Rendering/0x00874870_D3DDriver_D3DVertexShader_D3DVertexShader.cpp
// FUNCTION: 0x00874870
D3DDriver::D3DVertexShader::D3DVertexShader(const unsigned long *bytecode, IDirect3DDevice9 *dev,
                                            D3DGraphicsDriver *drv)
    : D3DResetable(drv), stateCache(&drv->stateCache), params(0), usesShaderSource(false), constants(0)
{
    device = dev;
    shader = 0;
    compiledBytecode = 0;
    unk1C = false;
    dev->CreateVertexShader(bytecode, &shader);
    ID3DXConstantTable *table;
    D3DXGetShaderConstantTable(bytecode, &table);
    ShaderConstantTable::ReadConstants(table, &constants);
    reinterpret_cast<ShaderConstantTable *>(&params)->ReadParameters(table);
    (table)->Release();
    unsigned int size;
    shader->GetFunction(0, &size);
    void *dst = ::operator new(size);
    memcpy(dst, bytecode, size);
    bytecodeCopy = dst;
}

// folded in the exe with Stub::GetDword_0x4 (0x00A222A0)
int Graphics::VertexShader::vf04()
{
    return unk4;
}

// folded in the exe with D3DResetable::OnDeviceLost (0x0086FF60)
void D3DDriver::D3DVertexShader::OnDeviceLost(int)
{
    IDirect3DVertexShader9 *s = shader;
    lost = true;
    if (s != 0)
    {
        s->Release();
    }
    shader = 0;
}

// folded in the exe with D3DVertexShader::SetParameterVector (0x00874290)
void D3DDriver::D3DVertexShader::SetParameterVector2(unsigned int a, int b)
{
    SetFloatConstant(reinterpret_cast<ShaderParameter *>(a), static_cast<unsigned int>(b), 0x10u);
}

// folded in the exe with Graphics::Shader::GetParameterByName (0x008740A0)
void *D3DDriver::D3DVertexShader::GetParameterByName(const char *name)
{
    return reinterpret_cast<ShaderConstantTable *>(&params)->FindParameterByName(
        *reinterpret_cast<const std::string *>(name));
}

// folded in the exe with Graphics::Shader::IsValid (0x008740B0)
bool D3DDriver::D3DVertexShader::IsValid() const
{
    if (lost != 0)
    {
        return false;
    }
    return shader != 0 ? true : false;
}

// folded in the exe with Graphics::Shader::GetMemoryFootprint (0x00872820)
void D3DDriver::D3DVertexShader::GetMemoryFootprint(void *tally)
{
    if (compiledBytecode != 0 && shader != 0)
    {
        unsigned int local = 0;
        shader->GetFunction(0, &local);
        static_cast<Graphics::MemoryFootprintTally *>(tally)->Add(reinterpret_cast<unsigned int>(shader), local);
    }
}

// folded in the exe with Fesl::TitleInfoImpl::GetPS3CommunicationId (0x00423DA0)
ECBase::ECDynArray<D3DDriver::ShaderConstant> *D3DDriver::D3DVertexShader::GetConstants()
{
    return &constants;
}
