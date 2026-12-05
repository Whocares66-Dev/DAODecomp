// The original translation unit of the object 0x008711C0..0x008740D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "D3DDriver/ShaderParameter.h"
#include <string.h>
#pragma function(memcpy)

template <> ECBase::ECDynArray<unsigned char>::ECDynArray(unsigned int count);

template <> ECBase::ECDynArray<D3DDriver::ShaderMember>::ECDynArray(unsigned int count);

static __forceinline void CopyColumn(unsigned *dst, unsigned **source, unsigned column)
{
    dst[0] = (*source)[column];
    dst[1] = (*source)[column + 4];
    dst[2] = (*source)[column + 8];
    dst[3] = (*source)[column + 12];
}

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include <d3dx9shader.h>
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/Shader.h"
#include "Graphics/RenderFX.h"
// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "D3DDriver/D3DRenderFX.h"
#include <d3d9.h>
#include <d3dx9effect.h>

// FUNCTION: 0x00AD3BB0 `dynamic initializer for 'ECBase::ECDynArray<D3DDriver::ShaderMember>::s_default''
template <> D3DDriver::ShaderMember ECBase::ECDynArray<D3DDriver::ShaderMember>::s_default = D3DDriver::ShaderMember();

// FUNCTION: 0x008711C0
unsigned D3DDriver::ShaderParameter::PackMember(unsigned *dst, unsigned **source, unsigned rows, unsigned columns,
                                                unsigned elements, unsigned *bytes, int memberKind)
{
    if (memberKind == 2)
    {
        CopyColumn(dst, source, 0);
        CopyColumn(dst + 4, source, 1);
        CopyColumn(dst + 8, source, 2);
        CopyColumn(dst + 12, source, 3);
        *source += 16;
        return 4;
    }

    if (rows == 1 && elements == rows)
    {
        memcpy(dst, *source, columns * 4);
        *source += columns;
        *bytes -= columns * sizeof(unsigned);
        return (columns - 1) / 4 + 1;
    }

    unsigned registersWritten = 0;
    if (columns < 4)
    {
        const unsigned stride = kind == 3 ? 1 : 4;
        for (unsigned element = 0; element < elements; ++element)
        {
            for (unsigned r = 0; r < rows; ++r)
            {
                if (columns > 0)
                {
                    unsigned *cursor = dst + registersWritten * stride;
                    for (unsigned c = columns; c > 0; --c)
                    {
                        *cursor++ = **source;
                        ++*source;
                        *bytes -= sizeof(unsigned);
                    }
                }
                ++registersWritten;
                if (*bytes <= 0)
                    return registersWritten;
            }
        }
    }
    else
    {
        unsigned wordCount = rows * columns;
        unsigned registers = (wordCount - 1) / 4 + 1;
        unsigned element = 0;
        if (elements > 0)
        {
            do
            {
                memcpy(dst, *source, wordCount * 4);
                unsigned *remaining = bytes;
                *source += wordCount;
                dst += registers * 4;
                registersWritten += registers;
                *remaining -= wordCount * sizeof(unsigned);
                if (*remaining <= 0)
                {
                    return registersWritten;
                }
                ++element;
            } while (element < elements);
        }
    }

    return registersWritten;
}

static __forceinline D3DDriver::ShaderConstantTable *ParameterTable(
    ECBase::ECDynArray<D3DDriver::ShaderParameter> &params)
{
    return reinterpret_cast<D3DDriver::ShaderConstantTable *>(&params);
}

template <class T> static __forceinline unsigned int PtrToUInt(T *p)
{
    return reinterpret_cast<unsigned int>(p);
}

static __forceinline D3DDriver::ShaderParameter *ParameterHandle(unsigned int reg)
{
    return reinterpret_cast<D3DDriver::ShaderParameter *>(reg);
}

// From src/Rendering/0x008713D0_D3DDriver_D3DPixelShader_OnDeviceLost.cpp
// FUNCTION: 0x008713D0
void D3DDriver::D3DPixelShader::OnDeviceLost(int unused)
{
    IDirect3DPixelShader9 *s = d3dResource;
    lost = true;
    if (s != 0)
    {
        s->Release();
        d3dResource = 0;
    }
}

// From src/Rendering/0x00871400_D3DDriver_D3DPixelShader_OnDeviceReset.cpp
// FUNCTION: 0x00871400
void D3DDriver::D3DPixelShader::OnDeviceReset(IDirect3DDevice9 *device)
{
    if (lost && bytecodeCopy)
    {
        this->device = device;
        lost = false;
        device->CreatePixelShader(static_cast<const DWORD *>(bytecodeCopy), &d3dResource);
    }
}

// From
// src/Rendering/0x00871430_D3DDriver_D3DPixelShader_GetParameterRegister.cpp
// FUNCTION: 0x00871430
int D3DDriver::D3DPixelShader::GetParameterRegister(const D3DPixelShader *param)
{
    if (param == 0)
    {
        return -1;
    }
    return (int)param->device;
}

// From
// src/Rendering/0x00871450_D3DDriver_D3DPixelShader_GetParameterRegisterByName.cpp
// FUNCTION: 0x00871450
int D3DDriver::D3DPixelShader::GetParameterRegisterByName(const std::string &name)
{
    ShaderParameter *parameter = ParameterTable(parameters)->FindParameterByName(name);
    if (parameter == 0)
    {
        return -1;
    }
    return parameter->registerIndex;
}

// From src/Rendering/0x00871470_D3DDriver_D3DPixelShader_SetBoolConstant.cpp
// FUNCTION: 0x00871470
void D3DDriver::D3DPixelShader::SetBoolConstant(ShaderParameter *param, const void *data, unsigned int size)
{
    if (param != 0 && param->kind == 3)
    {
        (*(IDirect3DDevice9 **)deviceRef)->SetPixelShaderConstantB(param->registerIndex, (const BOOL *)data, size >> 2);
    }
}

// From src/Rendering/0x008714B0_D3DDriver_D3DPixelShader_GetConstants.cpp
// FUNCTION: 0x008714B0
int *D3DDriver::D3DPixelShader::GetConstants()
{
    return (int *)&constants;
}

// From src/Rendering/0x008714F0_D3DDriver_D3DPixelShader_SetParameterBool.cpp
// FUNCTION: 0x008714F0
void D3DDriver::D3DPixelShader::SetParameterBool(unsigned reg, bool value)
{
    SetBoolConstant(ParameterHandle(reg), &value, 1u);
}

// FUNCTION: 0x00871690
void *D3DDriver::ShaderParameter::PackData(unsigned param_1, unsigned param_2, unsigned *param_3)
{
    static unsigned s_packBuffer[256 * 4];
    (volatile unsigned &)param_1 = param_1;
    *param_3 = 0;
    unsigned i = (1 < members.size());
    while (i < members.size())
    {
        ShaderMember &e = *members.GetOrDefault(i);
        *param_3 += PackMember(s_packBuffer + *param_3 * 4, reinterpret_cast<unsigned **>(&param_1), e.rows, e.columns,
                               e.elements, &param_2, e.f0);
        if (param_2 <= 0)
        {
            break;
        }
        ++i;
    }
    return s_packBuffer;
}

// From src/Rendering/0x00871790_D3DDriver_D3DPixelShader_SetFloatConstant.cpp
// FUNCTION: 0x00871790
void D3DDriver::D3DPixelShader::SetFloatConstant(ShaderParameter *param, unsigned int a, unsigned int b)
{
    if (param && param->kind == 1)
    {
        unsigned int n = 0;
        void *data = param->PackData(a, b, &n);
        unsigned int count = param->registerCount;
        if (n < count)
        {
            count = n;
        }
        ((D3DStateCache *)deviceRef)->SetPixelShaderConstantF(param->registerIndex, data, count, 0);
    }
}

// From src/Rendering/0x008717F0_D3DDriver_D3DPixelShader_SetIntConstant.cpp
// FUNCTION: 0x008717F0
void D3DDriver::D3DPixelShader::SetIntConstant(ShaderParameter *param, unsigned int a, unsigned int b)
{
    if (param != 0 && param->kind == 2)
    {
        unsigned int count = 0;
        void *data = param->PackData(a, b, &count);
        unsigned int n = param->registerCount;
        if (count < n)
        {
            n = count;
        }
        ((D3DStateCache *)deviceRef)->SetPixelShaderConstantI(param->registerIndex, data, n, 0);
    }
}

// From src/Rendering/0x00871880_D3DDriver_D3DPixelShader_SetParameterScalar.cpp
// FUNCTION: 0x00871880
void D3DDriver::D3DPixelShader::SetParameterScalar(int a, int b)
{
    this->SetFloatConstant(ParameterHandle(static_cast<unsigned int>(a)), static_cast<unsigned int>(b), 4u);
}

// From src/Rendering/0x008718A0_D3DDriver_D3DPixelShader_SetParameterData.cpp
// FUNCTION: 0x008718A0
void D3DDriver::D3DPixelShader::SetParameterData(ShaderParameter *param, const void *data, unsigned int size)
{
    if (param != 0 && data != 0)
    {
        switch (param->kind)
        {
        case 1:
            SetFloatConstant(param, (unsigned int)data, size);
            return;
        case 2:
            SetIntConstant(param, (unsigned int)data, size);
            return;
        case 3:
            SetBoolConstant(param, data, size);
            return;
        }
    }
}

// From src/Rendering/0x00871900_D3DDriver_D3DPixelShader_SetParameterVector.cpp
// FUNCTION: 0x00871900
void D3DDriver::D3DPixelShader::SetParameterVector(unsigned int reg, const float *data)
{
    SetFloatConstant(ParameterHandle(reg), PtrToUInt(data), 0x10u);
}

// From src/Rendering/0x00871920_D3DDriver_D3DPixelShader_SetParameterMatrix.cpp
// FUNCTION: 0x00871920
void D3DDriver::D3DPixelShader::SetParameterMatrix(int param1, int param2)
{
    SetFloatConstant(ParameterHandle(static_cast<unsigned int>(param1)), static_cast<unsigned int>(param2), 0x40u);
}

// FUNCTION: 0x00871CA0
inline D3DDriver::ShaderParameter::~ShaderParameter()
{
}

// FUNCTION: 0x00872510 std::vector<D3DDriver::ShaderConstant>::_Tidy
template __declspec(noinline) void std::vector<D3DDriver::ShaderConstant>::_Tidy();

// FUNCTION: 0x00872710 std::_Destroy_range<D3DDriver::ShaderParameter,std::allocator<D3DDriver::ShaderParameter>>
template __declspec(noinline) void std::_Destroy_range<D3DDriver::ShaderParameter,
                                                       std::allocator<D3DDriver::ShaderParameter> >(
    D3DDriver::ShaderParameter *, D3DDriver::ShaderParameter *, std::allocator<D3DDriver::ShaderParameter> &,
    std::_Nonscalar_ptr_iterator_tag);

// FUNCTION: 0x00872760 ECBase::ECDynArray<unsigned char>::operator=
template ECBase::ECDynArray<unsigned char> &ECBase::ECDynArray<unsigned char>::operator=(
    const ECBase::ECDynArray<unsigned char> &);

// FUNCTION: 0x00872780 ECBase::ECDynArray<D3DDriver::ShaderMember>::operator=
template ECBase::ECDynArray<D3DDriver::ShaderMember> &ECBase::ECDynArray<D3DDriver::ShaderMember>::operator=(
    const ECBase::ECDynArray<D3DDriver::ShaderMember> &);

// From src/Rendering/0x00872820_Graphics_Shader_GetMemoryFootprint.cpp
// FUNCTION: 0x00872820
void Graphics::Shader::GetMemoryFootprint(MemoryFootprintTally *tally)
{
    D3DDriver::D3DPixelShader *self = static_cast<D3DDriver::D3DPixelShader *>(this);
    if (self->compiledCode != 0 && self->d3dResource != 0)
    {
        unsigned int local = 0;
        self->d3dResource->GetFunction(0, &local);
        tally->Add(PtrToUInt(self->d3dResource), local);
    }
}

// FUNCTION: 0x00872D50
D3DDriver::ShaderParameter::ShaderParameter()
    : kind(0), registerIndex(0), registerCount(0), parameterShape(0), v2c(0), members(0)
{
}

// FUNCTION: 0x00872DD0
D3DDriver::ShaderParameter::ShaderParameter(const ShaderParameter &source) : v2c(0), members(0)
{
    name.assign(source.name, 0, std::string::npos);
    kind = source.kind;
    registerIndex = source.registerIndex;
    registerCount = source.registerCount;
    parameterShape = source.parameterShape;
    v2c = source.v2c;
    members = source.members;
}

void EmitShaderParameterDestructor(D3DDriver::ShaderParameter *p)
{
    p->D3DDriver::ShaderParameter::~ShaderParameter();
}

// FUNCTION: 0x00873010 std::vector<D3DDriver::ShaderParameter>::_Tidy
template __declspec(noinline) void std::vector<D3DDriver::ShaderParameter>::_Tidy();

// From src/Rendering/0x00873330_D3DDriver_D3DPixelShader_D3DPixelShader.cpp
// FUNCTION: 0x00873330
D3DDriver::D3DPixelShader::~D3DPixelShader()
{
    if (compiledCode != 0)
    {
        while (compiledCode->Release() > 0)
        {
        }
    }
    if (d3dResource != 0)
    {
        while (d3dResource->Release() > 0)
        {
        }
    }
    if (bytecodeCopy != 0)
    {
        operator delete(bytecodeCopy);
        bytecodeCopy = 0;
    }
}

// From src/Rendering/0x008739B0_D3DDriver_D3DPixelShader_D3DPixelShader.cpp
// FUNCTION: 0x008739B0
D3DDriver::D3DPixelShader::D3DPixelShader(const ECBase::ECString &file, const ECBase::ECString &entry,
                                          const ECBase::ECString &profile, IDirect3DDevice9 *dev,
                                          D3DGraphicsDriver *driver)
    : D3DResetable(driver), deviceRef(static_cast<int>(PtrToUInt(&driver->stateCache))), parameters(0),
      compiledFromSource(true), constants(0)
{
    bytecodeCopy = 0;
    d3dResource = 0;
    compiledCode = 0;
    unk1c = false;
    device = dev;
    ECBase::PoolString e(entry.c_str());
    ECBase::PoolString p(profile.c_str());
    entryPoint = ECBase::PoolCharString(e.begin(), e.end());
    shaderProfile = ECBase::PoolCharString(p.begin(), p.end());
    ID3DXBuffer *errors;
    ID3DXConstantTable *table;
    D3DXCompileShaderFromFileW(file.c_str(), 0, 0, entryPoint.c_str(), shaderProfile.c_str(), 1, &compiledCode, &errors,
                               &table);
    if (errors)
    {
        // Release builds strip the shader-error log branch, leaving two dead
        // unwind states (11: prev=8, 12: prev=11, action=0) in 0x00BDE5A4.
        if (0)
        {
            std::string errMsg;
            std::string errDetail;
            errMsg += errDetail;
        }
        errors->Release();
    }
    ParameterTable(parameters)->ReadParameters(table);
    table->Release();
    dev->CreatePixelShader(static_cast<const DWORD *>(compiledCode->GetBufferPointer()), &d3dResource);
}

// From src/Rendering/0x00873E40_D3DDriver_D3DPixelShader_D3DPixelShader.cpp
// FUNCTION: 0x00873E40
D3DDriver::D3DPixelShader::D3DPixelShader(const void *bytecode, IDirect3DDevice9 *dev, D3DGraphicsDriver *driver)
    : D3DResetable(driver), deviceRef(static_cast<int>(PtrToUInt(&driver->stateCache))), parameters(0),
      compiledFromSource(false), constants(0)
{
    device = dev;
    d3dResource = 0;
    compiledCode = 0;
    unk1c = false;
    bytecodeCopy = 0;

    dev->CreatePixelShader((const DWORD *)bytecode, &d3dResource);

    unsigned int size;
    ID3DXConstantTable *table;
    D3DXGetShaderConstantTable((const unsigned long *)bytecode, &table);
    ShaderConstantTable::ReadConstants(table, &constants);
    ParameterTable(parameters)->ReadParameters(table);
    table->Release();

    d3dResource->GetFunction(0, &size);

    void *copy = ::operator new(size);
    memcpy(copy, bytecode, size);
    bytecodeCopy = copy;
}

// folded in the exe with Stub::GetDword_0x18 (0x0096BDF0)
IDirect3DPixelShader9 *D3DDriver::D3DPixelShader::GetD3DPixelShader()
{
    return d3dResource;
}

// folded in the exe with Stub::GetDword_0x4 (0x00A222A0)
int D3DDriver::D3DPixelShader::vf04()
{
    return unk4;
}

// folded in the exe with Stub::GetDword_0x4 (0x00A222A0)
int Graphics::PixelShader::vf04()
{
    return unk4;
}

// folded in the exe with D3DPixelShader::SetParameterVector (0x00871900)
void D3DDriver::D3DPixelShader::SetParameterVector2(unsigned reg, float *data)
{
    SetFloatConstant(ParameterHandle(reg), PtrToUInt(data), 0x10u);
}

// folded in the exe with Graphics::Shader::GetParameterByName (0x008740A0)
void *D3DDriver::D3DPixelShader::GetParameterByName(const char *name)
{
    return ParameterTable(parameters)->FindParameterByName(*reinterpret_cast<const std::string *>(name));
}

// folded in the exe with Graphics::Shader::IsValid (0x008740B0)
bool D3DDriver::D3DPixelShader::IsValid()
{
    if (lost != 0)
    {
        return false;
    }
    return d3dResource != 0 ? true : false;
}

// folded in the exe with Graphics::Shader::GetMemoryFootprint (0x00872820)
void D3DDriver::D3DPixelShader::GetMemoryFootprint(int *tally)
{
    if (compiledCode != 0 && d3dResource != 0)
    {
        unsigned int local = 0;
        d3dResource->GetFunction(0, &local);
        reinterpret_cast<Graphics::MemoryFootprintTally *>(tally)->Add(PtrToUInt(d3dResource), local);
    }
}

// From src/Rendering/0x00873FB0_Graphics_RenderFX_RenderFX.cpp
// FUNCTION: 0x00873FB0 Graphics::RenderFX::~RenderFX

void EmitRenderFXDestructor(Graphics::RenderFX *p)
{
    Graphics::RenderFX tmp;
    p->Graphics::RenderFX::~RenderFX();
}

// From src/Rendering/0x00873FE0_D3DDriver_D3DRenderFX_D3DRenderFX.cpp
// FUNCTION: 0x00873FE0
D3DDriver::D3DRenderFX::D3DRenderFX(const void *data, IDirect3DDevice9 *device, unsigned int size)
{
    D3DXCreateEffect(device, data, size, 0, 0, 0, 0, &this->D3DRenderFX_data, 0);
}

// From src/Rendering/0x00874020_D3DDriver_D3DRenderFX_D3DRenderFX.cpp
// FUNCTION: 0x00874020
D3DDriver::D3DRenderFX::~D3DRenderFX()
{
    this->D3DRenderFX_data->Release();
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
