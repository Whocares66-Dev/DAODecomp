#pragma once
#include <string>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "D3DDriver/ShaderParameter.h"

struct ID3DXConstantTable;

namespace D3DDriver
{
class ShaderConstant
{
  public:
    bool operator<(const ShaderConstant &other) const
    {
        if (kind == other.kind)
            return registerIndex < other.registerIndex;
        return false;
    }

    ECBase::PoolCharString name;
    unsigned int kind;
    unsigned int registerIndex;
    unsigned int registerCount;
    bool colMajor;
};

// A shader's constant table: its parameters (0x4C bytes each) at +0
// (FindParameterByName 0x0087A0A0 reads first/last at +4/+8).
class ShaderConstantTable
{
  public:
    unsigned int GetRegisterCount(unsigned int rows, unsigned int columns, unsigned int elements,
                                  unsigned int bytes);                        // 0x0087A080
    ShaderParameter *FindParameterByName(const ECBase::PoolCharString &name); // 0x0087A0A0
    bool ReadMembers(ID3DXConstantTable *table, const char *handle,
                     ShaderParameter *parameter); // 0x0087AE70

    static void ReadConstants(ID3DXConstantTable *table,
                              ECBase::ECDynArray<ShaderConstant> *out); // 0x0087B280
    bool ReadParameters(ID3DXConstantTable *table);                     // 0x0087B450

    ECBase::ECDynArray<ShaderParameter> parameters; // +0x00
};
} // namespace D3DDriver
