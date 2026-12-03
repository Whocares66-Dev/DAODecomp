#include "D3DDriver/ShaderParameter.h"
#include <string.h>

#pragma function(memcpy)

template <> ECBase::ECDynArray<unsigned char>::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<D3DDriver::ShaderMember>::ECDynArray(unsigned int count);
template __declspec(noinline) void std::vector<unsigned char>::_Tidy() throw();
template __declspec(noinline) void std::vector<D3DDriver::ShaderMember>::_Tidy() throw();
template <> inline ECBase::ECDynArray<unsigned char>::~ECDynArray()
{
}
template <> inline ECBase::ECDynArray<D3DDriver::ShaderMember>::~ECDynArray()
{
}

static __forceinline void CopyColumn(unsigned *dst, unsigned **source, unsigned column)
{
    dst[0] = (*source)[column];
    dst[1] = (*source)[column + 4];
    dst[2] = (*source)[column + 8];
    dst[3] = (*source)[column + 12];
}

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

// FUNCTION: 0x00871CA0
D3DDriver::ShaderParameter::~ShaderParameter()
{
}

// FUNCTION: 0x00872760 ECBase::ECDynArray<unsigned char>::operator=
template ECBase::ECDynArray<unsigned char> &ECBase::ECDynArray<unsigned char>::operator=(
    const ECBase::ECDynArray<unsigned char> &);

// FUNCTION: 0x00872780 ECBase::ECDynArray<D3DDriver::ShaderMember>::operator=
template ECBase::ECDynArray<D3DDriver::ShaderMember> &ECBase::ECDynArray<D3DDriver::ShaderMember>::operator=(
    const ECBase::ECDynArray<D3DDriver::ShaderMember> &);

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
