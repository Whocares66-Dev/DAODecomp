#include "D3DDriver/ShaderConstantTable.h"
#include <string.h>

// FUNCTION: 0x0087A080
unsigned int D3DDriver::ShaderConstantTable::GetRegisterCount(int a1,
                                                              unsigned int a2,
                                                              int a3,
                                                              unsigned int a4) {
  if (a2 <= 4) {
    return a1 * a3;
  }
  return a4 >> 4;
}

// FUNCTION: 0x0087A0A0
D3DDriver::ShaderParameter *
D3DDriver::ShaderConstantTable::FindParameterByName(const std::string &name) {
  for (unsigned int i = 0; i < parameters.size(); ++i) {
    const ECBase::ECDynArray<ShaderParameter> &params = parameters;
    if (_stricmp(params[i].name.c_str(), name.c_str()) == 0)
      return parameters.GetOrDefault(i);
  }
  return 0;
}
