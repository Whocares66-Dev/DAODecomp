// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include <d3dx9shader.h>
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DStateCache.h"

// FUNCTION: 0x00872510 std::vector<D3DDriver::ShaderConstant>::_Tidy
// The exe expands the destructor inside the unit's loops over ShaderParameter ranges.
inline D3DDriver::ShaderParameter::~ShaderParameter()
{
}
template __declspec(noinline) std::vector<D3DDriver::ShaderConstant>::~vector();
// FUNCTION: 0x00872710 std::_Destroy_range<D3DDriver::ShaderParameter,std::allocator<D3DDriver::ShaderParameter>>
template __declspec(noinline) void std::_Destroy_range<D3DDriver::ShaderParameter,
                                                       std::allocator<D3DDriver::ShaderParameter> >(
    D3DDriver::ShaderParameter *, D3DDriver::ShaderParameter *, std::allocator<D3DDriver::ShaderParameter> &,
    std::_Nonscalar_ptr_iterator_tag);
// FUNCTION: 0x00873010 std::vector<D3DDriver::ShaderParameter>::_Tidy
template __declspec(noinline) std::vector<D3DDriver::ShaderParameter>::~vector();

static __forceinline D3DDriver::ShaderConstantTable *ParameterTable(
    ECBase::ECDynArray<D3DDriver::ShaderParameter> &params)
{
    return reinterpret_cast<D3DDriver::ShaderConstantTable *>(&params);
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
    SetFloatConstant(ParameterHandle(reg), reinterpret_cast<unsigned int>(data), 0x10u);
}

// From src/Rendering/0x00871920_D3DDriver_D3DPixelShader_SetParameterMatrix.cpp
// FUNCTION: 0x00871920
void D3DDriver::D3DPixelShader::SetParameterMatrix(int param1, int param2)
{
    SetFloatConstant(ParameterHandle(static_cast<unsigned int>(param1)), static_cast<unsigned int>(param2), 0x40u);
}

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
    : D3DResetable(driver), deviceRef(reinterpret_cast<int>(&driver->stateCache)), parameters(0),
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
        errors->Release();
    ParameterTable(parameters)->ReadParameters(table);
    table->Release();
    dev->CreatePixelShader(static_cast<const DWORD *>(compiledCode->GetBufferPointer()), &d3dResource);
}

// From src/Rendering/0x00873E40_D3DDriver_D3DPixelShader_D3DPixelShader.cpp
// FUNCTION: 0x00873E40
D3DDriver::D3DPixelShader::D3DPixelShader(const void *bytecode, IDirect3DDevice9 *dev, D3DGraphicsDriver *driver)
    : D3DResetable(driver), deviceRef(reinterpret_cast<int>(&driver->stateCache)), parameters(0),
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
    SetFloatConstant(ParameterHandle(reg), reinterpret_cast<unsigned int>(data), 0x10u);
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
        reinterpret_cast<Graphics::MemoryFootprintTally *>(tally)->Add(reinterpret_cast<unsigned int>(d3dResource),
                                                                       local);
    }
}
