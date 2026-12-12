#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "D3DDriver/ShaderMember.h"
namespace D3DDriver
{
class ShaderParameter
{
  public:
    enum Kind
    {
        Unknown = 0,
        Float4 = 1,
        Int4 = 2,
        Boolean = 3,
        Sampler = 4
    };

    ShaderParameter();
    ShaderParameter(const ShaderParameter &source);
    ~ShaderParameter()
    {
    }
    void *PackData(const void *data, unsigned bytes, unsigned *registers);
    unsigned PackMember(unsigned *dst, const unsigned **source, unsigned rows, unsigned columns, unsigned elements,
                        unsigned *bytes, int memberKind);
    ECBase::PoolCharString name;
    Kind kind;
    unsigned registerIndex;
    unsigned registerCount;
    int parameterShape;
    ECBase::ECDynArray<unsigned char> defaultValue;
    ECBase::ECDynArray<ShaderMember> members;
};
} // namespace D3DDriver
