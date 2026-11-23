#include <string.h>
#include "D3DDriver/ShaderConstantTable.h"

// FUNCTION: 0x0087A0A0
D3DDriver::ShaderParameter* D3DDriver::ShaderConstantTable::FindParameterByName(const std::string& name)
{
    for (unsigned int i = 0; i < parameters.size(); ++i) {
        const ECBase::ECDynArray<ShaderParameter>& params = parameters;
        if (_stricmp(params[i].name.c_str(), name.c_str()) == 0)
            return parameters.GetOrDefault(i);
    }
    return 0;
}
