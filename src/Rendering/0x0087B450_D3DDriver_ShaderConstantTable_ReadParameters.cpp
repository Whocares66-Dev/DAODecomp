#include <string.h>
#include <d3d9.h>
#include "D3DDriver/D3DVertexShader.h"
#include "D3DDriver/ShaderConstantTable.h"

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

struct D3DXCONSTANTTABLE_DESC
{
    LPCSTR Creator;
    DWORD Version;
    UINT Constants;
};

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

template <> ECBase::PoolCharString &ECBase::PoolCharString::assign(const char *, ECBase::PoolCharString::size_type);
template <> void std::vector<D3DDriver::ShaderParameter>::resize(size_type);
template <> void std::vector<unsigned char>::resize(size_type, unsigned char);
template <> unsigned char *ECBase::ECDynArray<unsigned char>::DataOrNull();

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

        reinterpret_cast<ECBase::PoolCharString &>(param->name).assign(cd.Name, strlen(cd.Name));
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
            param->unk28 = 2;
        }
        else if (cd.Rows * cd.Columns == 1)
        {
            param->unk28 = 3;
        }

        if (cd.DefaultValue != 0)
        {
            param->v2c.resize(param->registerCount << 4, 0);
            const void *src = cd.DefaultValue;
            unsigned int bytes = param->registerCount << 4;
            memcpy(param->v2c.DataOrNull(), src, bytes);
        }

        ReadMembers(table, handle, param);
    }
    return true;
}
