// The original translation unit of the object 0x008711C0..0x008740D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include "D3DDriver/ShaderParameter.h"
#include <string.h>
#include <d3dx9shader.h>
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DPixelShader.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/Shader.h"
#include <d3d9.h>

namespace ECBase
{
template <> inline void ECDynArrayResizeDefault(std::vector<D3DDriver::ShaderMember> &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

static inline void CopyColumn(unsigned *dst, const unsigned **source, unsigned column)
{
    dst[0] = (*source)[column];
    dst[1] = (*source)[column + 4];
    dst[2] = (*source)[column + 8];
    dst[3] = (*source)[column + 12];
}

// FUNCTION: 0x008711C0
unsigned D3DDriver::ShaderParameter::PackMember(unsigned *dst, const unsigned **source, unsigned rows, unsigned columns,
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

// FUNCTION: 0x008713D0
void D3DDriver::D3DPixelShader::OnDeviceLost(IDirect3DDevice9 *)
{
    IDirect3DPixelShader9 *s = d3dResource;
    lost = true;
    if (s != 0)
    {
        s->Release();
        d3dResource = 0;
    }
}

// FUNCTION: 0x00871400
void D3DDriver::D3DPixelShader::OnDeviceReset(IDirect3DDevice9 *device)
{
    if (lost && bytecodeCopy)
    {
        this->device = device;
        lost = false;
        device->CreatePixelShader(bytecodeCopy, &d3dResource);
    }
}

// FUNCTION: 0x00871430
int D3DDriver::D3DPixelShader::GetParameterRegister(const ShaderParameter *param)
{
    if (param == 0)
    {
        return -1;
    }
    return param->registerIndex;
}

// FUNCTION: 0x00871450
int D3DDriver::D3DPixelShader::GetParameterRegisterByName(const ECBase::PoolCharString &name)
{
    ShaderParameter *parameter = parameters.FindParameterByName(name);
    if (parameter == 0)
    {
        return -1;
    }
    return parameter->registerIndex;
}

// FUNCTION: 0x00871470
void D3DDriver::D3DPixelShader::SetBoolConstant(ShaderParameter *param, const void *data, unsigned int size)
{
    if (param != 0 && param->kind == 3)
    {
        stateCache->device->SetPixelShaderConstantB(param->registerIndex, static_cast<const BOOL *>(data),
                                                    size / sizeof(BOOL));
    }
}

// FUNCTION: 0x008714B0
ECBase::ECDynArray<D3DDriver::ShaderConstant> *D3DDriver::D3DPixelShader::GetConstants()
{
    return &constants;
}

// FUNCTION: 0x008714C0 std::vector<D3DDriver::ShaderMember>::size
// FUNCTION: 0x008714F0
void D3DDriver::D3DPixelShader::SetParameterBool(ShaderParameter *parameter, bool value)
{
    SetBoolConstant(parameter, &value, sizeof(value));
}

// FUNCTION: 0x00871510 std::_Copy_opt<D3DDriver::ShaderMember *,D3DDriver::ShaderMember *>
// FUNCTION: 0x00871570 std::_Uninit_copy<D3DDriver::ShaderMember *,D3DDriver::ShaderMember *,std::allocator<D3DDriver::ShaderMember> >
// FUNCTION: 0x008715A0 std::_Copy_backward_opt<D3DDriver::ShaderMember *,D3DDriver::ShaderMember *>
// FUNCTION: 0x00871600 stdext::unchecked_copy<D3DDriver::ShaderMember *,D3DDriver::ShaderMember *>
// FUNCTION: 0x00871660 std::_Uninit_fill_n<D3DDriver::ShaderMember *,unsigned int,D3DDriver::ShaderMember,std::allocator<D3DDriver::ShaderMember> >
// FUNCTION: 0x00871690
void *D3DDriver::ShaderParameter::PackData(const void *data, unsigned param_2, unsigned *param_3)
{
    static unsigned s_packBuffer[256 * 4];
    const unsigned *param_1 = static_cast<const unsigned *>(data);
    *param_3 = 0;
    unsigned i = (1 < members.size());
    while (i < members.size())
    {
        ShaderMember &e = members[i];
        *param_3 += PackMember(s_packBuffer + *param_3 * 4, &param_1, e.rows, e.columns, e.elements, &param_2, e.f0);
        if (param_2 <= 0)
        {
            break;
        }
        ++i;
    }
    return s_packBuffer;
}

// FUNCTION: 0x00871790
void D3DDriver::D3DPixelShader::SetFloatConstant(ShaderParameter *param, const void *a, unsigned int b)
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
        stateCache->SetPixelShaderConstantF(param->registerIndex, data, count, 0);
    }
}

// FUNCTION: 0x008717F0
void D3DDriver::D3DPixelShader::SetIntConstant(ShaderParameter *param, const void *a, unsigned int b)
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
        stateCache->SetPixelShaderConstantI(param->registerIndex, data, n, 0);
    }
}

// FUNCTION: 0x00871850 stdext::_Unchecked_move_backward<D3DDriver::ShaderMember *,D3DDriver::ShaderMember *>
// FUNCTION: 0x00871880
void D3DDriver::D3DPixelShader::SetParameterScalar(ShaderParameter *parameter, const float *b)
{
    SetFloatConstant(parameter, b, sizeof(*b));
}

// FUNCTION: 0x008718A0
void D3DDriver::D3DPixelShader::SetParameterData(ShaderParameter *param, const void *data, unsigned int size)
{
    if (param != 0 && data != 0)
    {
        switch (param->kind)
        {
        case 1:
            SetFloatConstant(param, data, size);
            return;
        case 2:
            SetIntConstant(param, data, size);
            return;
        case 3:
            SetBoolConstant(param, data, size);
            return;
        }
    }
}

// FUNCTION: 0x00871900
void D3DDriver::D3DPixelShader::SetParameterVector(ShaderParameter *parameter, const float *data)
{
    SetFloatConstant(parameter, data, 4 * sizeof(*data));
}

// FUNCTION: 0x00871920
void D3DDriver::D3DPixelShader::SetParameterMatrix(ShaderParameter *parameter, const float *param2)
{
    SetFloatConstant(parameter, param2, 16 * sizeof(*param2));
}

// FUNCTION: 0x00871940 std::vector<D3DDriver::ShaderMember>::erase
// FUNCTION: 0x008719A0 std::vector<D3DDriver::ShaderMember>::_Ufill
// FUNCTION: 0x00871B40 std::vector<D3DDriver::ShaderMember>::_Ucopy<D3DDriver::ShaderMember *>
// FUNCTION: 0x00871B70 std::allocator<D3DDriver::ShaderConstant>::destroy
// FUNCTION: 0x00871BA0 std::vector<D3DDriver::ShaderMember>::clear
// FUNCTION: 0x00871BE0 std::_Destroy_range<D3DDriver::ShaderConstant,std::allocator<D3DDriver::ShaderConstant> >
// FUNCTION: 0x00871C20 std::_Construct<D3DDriver::ShaderConstant,D3DDriver::ShaderConstant>
// FUNCTION: 0x00871CA0 D3DDriver::ShaderParameter::~ShaderParameter
// FUNCTION: 0x00871CE0 std::_Copy_opt<D3DDriver::ShaderConstant *,D3DDriver::ShaderConstant *,std::forward_iterator_tag>
// FUNCTION: 0x00871D30 std::_Copy_backward_opt<D3DDriver::ShaderConstant *,D3DDriver::ShaderConstant *,std::forward_iterator_tag>
// FUNCTION: 0x00871EA0 std::vector<D3DDriver::ShaderConstant>::_Destroy
// FUNCTION: 0x00871EC0 std::_Fill<D3DDriver::ShaderConstant *,D3DDriver::ShaderConstant>
// FUNCTION: 0x00871FA0 std::_Copy_backward_opt<D3DDriver::ShaderConstant *,D3DDriver::ShaderConstant *>
// FUNCTION: 0x008722E0 stdext::unchecked_copy<D3DDriver::ShaderConstant *,D3DDriver::ShaderConstant *>
// FUNCTION: 0x00872340 std::allocator<D3DDriver::ShaderParameter>::destroy
// FUNCTION: 0x00872380 std::vector<D3DDriver::ShaderMember>::operator=
// FUNCTION: 0x00872510 std::vector<D3DDriver::ShaderConstant>::_Tidy
// FUNCTION: 0x00872550 std::vector<D3DDriver::ShaderMember>::resize(unsigned int,D3DDriver::ShaderMember)
// FUNCTION: 0x00872640 std::vector<D3DDriver::ShaderConstant>::erase
// FUNCTION: 0x008726A0 std::vector<D3DDriver::ShaderConstant>::_Ufill
// FUNCTION: 0x008726E0 stdext::_Unchecked_move_backward<D3DDriver::ShaderConstant *,D3DDriver::ShaderConstant *>
// FUNCTION: 0x00872710 std::_Destroy_range<D3DDriver::ShaderParameter,std::allocator<D3DDriver::ShaderParameter>>
// FUNCTION: 0x00872760 ECBase::ECDynArray<unsigned char>::operator=
// FUNCTION: 0x00872780 ECBase::ECDynArray<D3DDriver::ShaderMember>::operator=
// FUNCTION: 0x008727A0 std::vector<D3DDriver::ShaderMember>::resize(unsigned int)
template __declspec(noinline) void std::vector<D3DDriver::ShaderMember>::resize(size_type);

// FUNCTION: 0x00872820
void D3DDriver::D3DPixelShader::GetMemoryFootprint(Graphics::MemoryFootprintTally *tally)
{
    if (compiledCode != 0 && d3dResource != 0)
    {
        unsigned int local = 0;
        d3dResource->GetFunction(0, &local);
        tally->Add(d3dResource, local);
    }
}

// FUNCTION: 0x00872870 ECBase::ECDynArray<D3DDriver::ShaderMember>::ECDynArray
// FUNCTION: 0x008728D0 std::vector<D3DDriver::ShaderParameter>::_Destroy
// FUNCTION: 0x00872C10 std::_Fill<D3DDriver::ShaderParameter *,D3DDriver::ShaderParameter>
// FUNCTION: 0x00872C70 std::_Copy_opt<D3DDriver::ShaderParameter *,D3DDriver::ShaderParameter *,std::forward_iterator_tag>
// FUNCTION: 0x00872CE0 std::_Copy_backward_opt<D3DDriver::ShaderParameter *,D3DDriver::ShaderParameter *,std::forward_iterator_tag>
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

// FUNCTION: 0x00872E90 std::vector<D3DDriver::ShaderConstant>::resize
// FUNCTION: 0x00872FB0 std::_Copy_backward_opt<D3DDriver::ShaderParameter *,D3DDriver::ShaderParameter *>
// FUNCTION: 0x00873010 std::vector<D3DDriver::ShaderParameter>::_Tidy
template __declspec(noinline) void std::vector<D3DDriver::ShaderParameter>::_Tidy();

// FUNCTION: 0x00873050 stdext::unchecked_copy<D3DDriver::ShaderParameter *,D3DDriver::ShaderParameter *>
// FUNCTION: 0x00873160 ECBase::ECDynArray<D3DDriver::ShaderConstant>::ECDynArray
// FUNCTION: 0x008731E0 std::vector<D3DDriver::ShaderParameter>::erase
// FUNCTION: 0x00873240 stdext::_Unchecked_move_backward<D3DDriver::ShaderParameter *,D3DDriver::ShaderParameter *>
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
        ::operator delete(bytecodeCopy);
        bytecodeCopy = 0;
    }
}

// FUNCTION: 0x00873460 [thunk]:D3DDriver::D3DPixelShader::`vector deleting destructor'
// FUNCTION: 0x00873470 D3DDriver::D3DPixelShader::`scalar deleting destructor'
// FUNCTION: 0x00873490 std::vector<D3DDriver::ShaderParameter>::_Ufill
// FUNCTION: 0x00873810 std::vector<D3DDriver::ShaderParameter>::resize
// FUNCTION: 0x00873940 ECBase::ECDynArray<D3DDriver::ShaderParameter>::ECDynArray
// FUNCTION: 0x008739B0
D3DDriver::D3DPixelShader::D3DPixelShader(const ECBase::ECString &file, const ECBase::ECString &entry,
                                          const ECBase::ECString &profile, IDirect3DDevice9 *dev,
                                          D3DGraphicsDriver *driver)
    : D3DResetable(driver), stateCache(&driver->stateCache), parameters(), compiledFromSource(true), constants(0)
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
    D3DXCompileShaderFromFileW(file.c_str(), 0, 0, entryPoint.c_str(), shaderProfile.c_str(), D3DXSHADER_DEBUG,
                               &compiledCode, &errors, &table);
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
    parameters.ReadParameters(table);
    table->Release();
    dev->CreatePixelShader(static_cast<const DWORD *>(compiledCode->GetBufferPointer()), &d3dResource);
}

// FUNCTION: 0x00873E40
D3DDriver::D3DPixelShader::D3DPixelShader(const void *bytecode, IDirect3DDevice9 *dev, D3DGraphicsDriver *driver)
    : D3DResetable(driver), stateCache(&driver->stateCache), parameters(), compiledFromSource(false), constants(0)
{
    device = dev;
    d3dResource = 0;
    compiledCode = 0;
    unk1c = false;
    bytecodeCopy = 0;

    const DWORD *code = static_cast<const DWORD *>(bytecode);
    dev->CreatePixelShader(code, &d3dResource);

    unsigned int size;
    ID3DXConstantTable *table;
    D3DXGetShaderConstantTable(code, &table);
    ShaderConstantTable::ReadConstants(table, &constants);
    parameters.ReadParameters(table);
    table->Release();

    d3dResource->GetFunction(0, &size);

    DWORD *copy = static_cast<DWORD *>(::operator new(size));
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
void D3DDriver::D3DPixelShader::SetParameterVector2(ShaderParameter *parameter, const float *data)
{
    SetFloatConstant(parameter, data, 4 * sizeof(*data));
}

// FUNCTION: 0x008740A0
D3DDriver::ShaderParameter *D3DDriver::D3DPixelShader::GetParameterByName(const ECBase::PoolCharString &name)
{
    return parameters.FindParameterByName(name);
}

// FUNCTION: 0x008740B0
bool D3DDriver::D3DPixelShader::IsValid() const
{
    if (lost != 0)
    {
        return false;
    }
    return d3dResource != 0 ? true : false;
}

// FUNCTION: 0x00AD3BB0 `dynamic initializer for 'ECBase::ECDynArray<D3DDriver::ShaderMember>::s_default''
template <> D3DDriver::ShaderMember ECBase::ECDynArray<D3DDriver::ShaderMember>::s_default = D3DDriver::ShaderMember();
