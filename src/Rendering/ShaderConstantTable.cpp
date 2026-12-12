// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include <d3dx9shader.h>
#include <algorithm>
#include <functional>
#include <new>
#include "ECBase/ECString.h"
#include "D3DDriver/ShaderConstantTable.h"
#include <string.h>

// FUNCTION: 0x0087A080
unsigned int D3DDriver::ShaderConstantTable::GetRegisterCount(int rows, unsigned int columns, int elements,
                                                              unsigned int bytes)
{
    if (columns <= 4)
    {
        return rows * elements;
    }
    return bytes / (4 * sizeof(float));
}

// FUNCTION: 0x0087A0A0
D3DDriver::ShaderParameter *D3DDriver::ShaderConstantTable::FindParameterByName(const ECBase::PoolCharString &name)
{
    const ECBase::ECDynArray<ShaderParameter> &params = parameters;
    for (unsigned int i = 0; i < params.size(); ++i)
    {
        if (_stricmp(params[i].name.c_str(), name.c_str()) == 0)
            return &parameters[i];
    }
    return 0;
}

// FUNCTION: 0x0087A160 std::swap<D3DDriver::ShaderConstant>
// FUNCTION: 0x0087A270 std::_Push_heap<D3DDriver::ShaderConstant *,int,D3DDriver::ShaderConstant,std::less<D3DDriver::ShaderConstant> >
// FUNCTION: 0x0087A370 std::_Rotate<D3DDriver::ShaderConstant *,int,D3DDriver::ShaderConstant>
// FUNCTION: 0x0087A560 std::_Med3<D3DDriver::ShaderConstant *,std::less<D3DDriver::ShaderConstant> >
// FUNCTION: 0x0087A5D0 std::_Adjust_heap<D3DDriver::ShaderConstant *,int,D3DDriver::ShaderConstant,std::less<D3DDriver::ShaderConstant> >
// FUNCTION: 0x0087A750 std::_Pop_heap<D3DDriver::ShaderConstant *,int,D3DDriver::ShaderConstant,std::less<D3DDriver::ShaderConstant> >
// FUNCTION: 0x0087A850 std::_Median<D3DDriver::ShaderConstant *,std::less<D3DDriver::ShaderConstant> >
// FUNCTION: 0x0087A910 std::_Make_heap<D3DDriver::ShaderConstant *,int,D3DDriver::ShaderConstant,std::less<D3DDriver::ShaderConstant> >
// FUNCTION: 0x0087A9B0 std::vector<D3DDriver::ShaderMember>::insert
// FUNCTION: 0x0087AA70 std::_Unguarded_partition<D3DDriver::ShaderConstant *,std::less<D3DDriver::ShaderConstant> >
// FUNCTION: 0x0087AC70 std::_Insertion_sort<D3DDriver::ShaderConstant *,std::less<D3DDriver::ShaderConstant> >
// FUNCTION: 0x0087AD00 std::vector<D3DDriver::ShaderMember>::push_back
// FUNCTION: 0x0087ADB0 std::_Sort_heap<D3DDriver::ShaderConstant *,std::less<D3DDriver::ShaderConstant> >

// FUNCTION: 0x0087AE70
bool D3DDriver::ShaderConstantTable::ReadMembers(ID3DXConstantTable *table, D3DXHANDLE handle,
                                                 ShaderParameter *parameter)
{
    UINT count = 1;
    D3DXCONSTANT_DESC desc;
    if (FAILED(table->GetConstantDesc(handle, &desc, &count)))
        return false;
    if (count != 1)
        return false;

    switch (desc.RegisterSet)
    {
    case D3DXRS_BOOL:
        break;
    case D3DXRS_INT4:
        break;
    case D3DXRS_FLOAT4:
        break;
    case D3DXRS_SAMPLER:
        break;
    default:
        return false;
    }

    ShaderMember member;
    member.rows = desc.Rows;
    member.columns = desc.Columns;
    member.elements = desc.Elements;

    if (desc.RegisterSet == D3DXRS_SAMPLER)
    {
        member.f4 = table->GetSamplerIndex(handle);
        member.f8 = 0;
    }
    else
    {
        member.f4 = desc.RegisterIndex;
        member.f8 = GetRegisterCount(desc.Rows, desc.Columns, desc.Elements, desc.Bytes);
    }

    if (desc.Class == D3DXPC_MATRIX_COLUMNS)
        member.f0 = 2;
    else if (desc.Columns >= 4 || (desc.Rows == 1 && desc.Elements == 1))
        member.f0 = 1;
    else
        member.f0 = 0;

    member.f18 = member.elements * member.columns * member.rows * sizeof(float);
    parameter->members.push_back(member);
    if (desc.Class == D3DXPC_STRUCT)
    {
        for (unsigned i = 0; i < desc.StructMembers; ++i)
        {
            D3DXHANDLE child = table->GetConstant(handle, i);
            if (!ReadMembers(table, child, parameter))
                return false;
        }
    }
    return true;
}

namespace
{
// Preserves the original ReadConstants stack cleanup without the STL destructor
// reset stores, while keeping D3DDriver::ShaderConstant::~ShaderConstant()
// (38B) ODR-consistent with D3DPixelShader.cpp and D3DVertexShader.cpp.
struct ScopedShaderConstant
{
    unsigned char storage[sizeof(D3DDriver::ShaderConstant)];
    inline D3DDriver::ShaderConstant &value()
    {
        return *reinterpret_cast<D3DDriver::ShaderConstant *>(storage);
    }
    inline ScopedShaderConstant()
    {
        new (storage) D3DDriver::ShaderConstant();
    }
    inline ~ScopedShaderConstant()
    {
        ECBase::PoolCharString &name = value().name;
        if (name.capacity() >= 16)
            name.get_allocator().deallocate(&name[0], name.capacity() + 1);
    }
};
} // namespace

static const unsigned int s_registerSetKind[3] = {2, 1, 0};

// FUNCTION: 0x0087AFE0 std::vector<D3DDriver::ShaderConstant>::insert
// FUNCTION: 0x0087B090 std::_Sort<D3DDriver::ShaderConstant *,int,std::less<D3DDriver::ShaderConstant> >
// FUNCTION: 0x0087B1E0 std::vector<D3DDriver::ShaderConstant>::push_back

// FUNCTION: 0x0087B280
void D3DDriver::ShaderConstantTable::ReadConstants(ID3DXConstantTable *table, ECBase::ECDynArray<ShaderConstant> *out)
{
    union {
        UINT count;
        std::less<ShaderConstant> predicate;
    } work;
    D3DXCONSTANTTABLE_DESC tableDesc;
    D3DXCONSTANT_DESC desc;
    table->GetDesc(&tableDesc);
    for (unsigned int i = 0; i < tableDesc.Constants; ++i)
    {
        D3DXHANDLE handle = table->GetConstant(0, i);
        work.count = 1;
        table->GetConstantDesc(handle, &desc, &work.count);
        if (desc.RegisterSet != D3DXRS_SAMPLER)
        {
            ScopedShaderConstant holder;
            ShaderConstant &constant = holder.value();
            constant.registerIndex = desc.RegisterIndex;
            constant.registerCount = desc.RegisterCount;
            constant.name.assign(desc.Name, strlen(desc.Name));
            constant.colMajor = desc.Class == D3DXPC_MATRIX_COLUMNS;
            constant.kind = s_registerSetKind[desc.RegisterSet];
            out->push_back(constant);
        }
    }

    // Reuse the descriptor count's stack slot for the empty VC8 sort predicate.
    new (&work.predicate) std::less<ShaderConstant>();
    std::sort(out->begin(), out->end(), work.predicate);
}

// FUNCTION: 0x0087B420 std::vector<D3DDriver::ShaderParameter>::resize(unsigned int)
template __declspec(noinline) void std::vector<D3DDriver::ShaderParameter>::resize(size_type);

// FUNCTION: 0x0087B450
bool D3DDriver::ShaderConstantTable::ReadParameters(ID3DXConstantTable *table)
{
    D3DXCONSTANTTABLE_DESC desc;
    if (FAILED(table->GetDesc(&desc)))
        return false;

    parameters.resize(desc.Constants);
    for (unsigned int i = 0; i < desc.Constants; ++i)
    {
        ShaderParameter *param = &parameters[i];
        D3DXHANDLE handle = table->GetConstant(0, i);
        D3DXCONSTANT_DESC cd;
        UINT count = 1;
        if (FAILED(table->GetConstantDesc(handle, &cd, &count)) || count != 1)
            return false;

        param->name.assign(cd.Name, strlen(cd.Name));
        switch (cd.RegisterSet)
        {
        case D3DXRS_BOOL:
            param->kind = 3;
            break;
        case D3DXRS_INT4:
            param->kind = 2;
            break;
        case D3DXRS_FLOAT4:
            param->kind = 1;
            break;
        case D3DXRS_SAMPLER:
            param->kind = 4;
            break;
        default:
            return false;
        }

        if (cd.RegisterSet == D3DXRS_SAMPLER)
        {
            param->registerIndex = table->GetSamplerIndex(handle);
        }
        else
        {
            param->registerIndex = cd.RegisterIndex;
            param->registerCount = cd.RegisterCount;
        }

        if (cd.Class == D3DXPC_MATRIX_COLUMNS)
        {
            param->parameterShape = 2;
        }
        else if (cd.Rows * cd.Columns == 1)
        {
            param->parameterShape = 3;
        }

        if (cd.DefaultValue != 0)
        {
            param->v2c.Resize(param->registerCount * 4 * sizeof(float), 0);
            const unsigned int bytes = param->registerCount * 4 * sizeof(float);
            memcpy(param->v2c.DataOrNull(), cd.DefaultValue, bytes);
        }

        ReadMembers(table, handle, param);
    }
    return true;
}
