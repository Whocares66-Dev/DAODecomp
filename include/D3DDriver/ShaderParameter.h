#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "D3DDriver/ShaderMember.h"
namespace D3DDriver
{
class ShaderParameter
{
  public:
    ShaderParameter();
    ShaderParameter(const ShaderParameter &source);
    ~ShaderParameter()
    {
    }
    void *PackData(const void *data, unsigned bytes, unsigned *registers);
    unsigned PackMember(unsigned *dst, const unsigned **source, unsigned rows, unsigned columns, unsigned elements,
                        unsigned *bytes, int memberKind);
    ECBase::PoolCharString name;
    int kind;
    unsigned registerIndex;
    unsigned registerCount;
    int parameterShape;
    ECBase::ECDynArray<unsigned char> v2c;
    ECBase::ECDynArray<ShaderMember> members;
};
} // namespace D3DDriver
