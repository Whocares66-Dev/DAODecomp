#include <d3d9.h>
#include "D3DDriver/D3DVertexShader.h"
#include "D3DDriver/ShaderConstantTable.h"

// The VC8 build include path has d3d9.h but omits d3dx9shader.h; ID3DXBuffer
// comes from D3DVertexShader.h.
typedef const char *D3DXHANDLE;
enum D3DXREGISTER_SET
{
    D3DXRS_BOOL,
    D3DXRS_INT4,
    D3DXRS_FLOAT4,
    D3DXRS_SAMPLER
};
enum D3DXPARAMETER_CLASS
{
    D3DXPC_SCALAR,
    D3DXPC_VECTOR,
    D3DXPC_MATRIX_ROWS,
    D3DXPC_MATRIX_COLUMNS,
    D3DXPC_OBJECT,
    D3DXPC_STRUCT
};

struct D3DXCONSTANTTABLE_DESC;
struct D3DXCONSTANT_DESC
{
    LPCSTR Name;
    D3DXREGISTER_SET RegisterSet;
    UINT RegisterIndex;
    UINT RegisterCount;
    D3DXPARAMETER_CLASS Class;
    UINT Type;
    UINT Rows;
    UINT Columns;
    UINT Elements;
    UINT StructMembers;
    UINT Bytes;
    LPCVOID DefaultValue;
};

struct ID3DXConstantTable : ID3DXBuffer
{
    virtual HRESULT STDMETHODCALLTYPE GetDesc(D3DXCONSTANTTABLE_DESC *) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetConstantDesc(D3DXHANDLE, D3DXCONSTANT_DESC *, UINT *) = 0;
    virtual UINT STDMETHODCALLTYPE GetSamplerIndex(D3DXHANDLE) = 0;
    virtual D3DXHANDLE STDMETHODCALLTYPE GetConstant(D3DXHANDLE, UINT) = 0;
};

unsigned int D3DDriver::ShaderConstantTable::GetRegisterCount(int rows, unsigned int columns, int elements,
                                                              unsigned int bytes)
{
    if (columns <= 4)
        return rows * elements;
    return bytes >> 4;
}

// FUNCTION: 0x0087AE70
bool D3DDriver::ShaderConstantTable::ReadMembers(ID3DXConstantTable *table, const char *handle,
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
