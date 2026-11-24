#include "../../include/Graphics/Shader.h"

namespace Graphics {
typedef void (__thiscall *ShaderQueryFn)(void* self, void* obj, int flags, unsigned int* out);
}

// From src/Rendering/0x00872820_Graphics_Shader_GetMemoryFootprint.cpp
// FUNCTION: 0x00872820
void Graphics::Shader::GetMemoryFootprint(MemoryFootprintTally* tally)
{
    if (unk14 != 0 && unk18 != 0) {
        unsigned int local = 0;
        ShaderTokenVtable* vt = unk18->vftablePtr;
        ((ShaderQueryFn)vt->slot4)(vt, unk18, 0, &local);
        tally->Add(unk18, local);
    }
}

// From src/Rendering/0x008740A0_Graphics_Shader_GetParameterByName.cpp
// FUNCTION: 0x008740A0
void* Graphics::Shader::GetParameterByName(const std::string& name)
{
    return constants.FindParameterByName(name);
}

// From src/Rendering/0x008740B0_Graphics_Shader_IsValid.cpp
// FUNCTION: 0x008740B0
bool Graphics::Shader::IsValid() const
{
    if (unk10 != 0) {
        return false;
    }
    return unk18 != 0 ? true : false;
}
