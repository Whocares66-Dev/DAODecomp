#pragma once
#include <string>
#include "ECBase/ECDynArray.h"
#include "D3DDriver/ShaderMember.h"
namespace D3DDriver
{
class ShaderParameter
{
  public:
    ShaderParameter();
    ShaderParameter(const ShaderParameter &source);
    ~ShaderParameter();
    void *PackData(unsigned data, unsigned bytes, unsigned *registers);
    unsigned PackMember(unsigned *dst, unsigned **source, unsigned rows, unsigned columns, unsigned elements,
                        unsigned *bytes, int memberKind);
    std::string name;
    union {
        int kind;
        int unk1C;
        int type;
    };
    union {
        unsigned registerIndex;
        unsigned startRegister;
        unsigned unk20;
    };
    union {
        unsigned registerCount;
        unsigned count;
        unsigned unk24;
    };
    int unk28;
    ECBase::ECDynArray<unsigned char> v2c;
    ECBase::ECDynArray<ShaderMember> members;
};
} // namespace D3DDriver
