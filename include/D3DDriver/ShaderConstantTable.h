#pragma once
#include <string>
#include "ECBase/ECDynArray.h"
#include "D3DDriver/ShaderParameter.h"

struct ID3DXConstantTable;

namespace D3DDriver
{
class D3DGraphicsDriver;
class ShaderConstant;
// A shader's constant table: its parameters (0x4C bytes each) at +0
// (FindParameterByName 0x0087A0A0 reads first/last at +4/+8).
class ShaderConstantTable
{
  public:
    unsigned int GetRegisterCount(int rows, unsigned int columns, int elements,
                                  unsigned int bytes);             // 0x0087A080
    ShaderParameter *FindParameterByName(const std::string &name); // 0x0087A0A0
    bool ReadMembers(ID3DXConstantTable *table, const char *handle,
                     ShaderParameter *parameter); // 0x0087AE70

    static void ReadConstants(D3DGraphicsDriver *table,
                              ECBase::ECDynArray<ShaderConstant> *out); // 0x0087B280
    void ReadParameters(D3DGraphicsDriver *table);                      // read from an ID3DXConstantTable
    bool ReadParameters(ID3DXConstantTable *table);                     // 0x0087B450

    ECBase::ECDynArray<ShaderParameter> parameters; // +0x00
};
} // namespace D3DDriver
