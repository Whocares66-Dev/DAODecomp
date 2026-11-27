#include "Graphics/Shader.h"

namespace Graphics {
typedef void(__thiscall *ShaderQueryFn)(void *self, void *obj, int flags,
                                        unsigned int *out);
}

// From src/Rendering/0x00872820_Graphics_Shader_GetMemoryFootprint.cpp
// FUNCTION: 0x00872820
void Graphics::Shader::GetMemoryFootprint(MemoryFootprintTally *tally) {
  if (*reinterpret_cast<void **>((char *)this + 0x14) != 0 &&
      *reinterpret_cast<ShaderHolderPointer *>((char *)this + 0x18) != 0) {
    unsigned int local = 0;
    ShaderTokenVtable *vt =
        (*reinterpret_cast<ShaderHolderPointer *>((char *)this + 0x18))
            ->vftablePtr;
    ((ShaderQueryFn)vt->slot4)(
        vt, *reinterpret_cast<ShaderHolderPointer *>((char *)this + 0x18), 0,
        &local);
    tally->Add(*reinterpret_cast<ShaderHolderPointer *>((char *)this + 0x18),
               local);
  }
}

// From src/Rendering/0x008740A0_Graphics_Shader_GetParameterByName.cpp
// FUNCTION: 0x008740A0
void *Graphics::Shader::GetParameterByName(const std::string &name) {
  return reinterpret_cast<D3DDriver::ShaderConstantTable *>((char *)this + 0x28)
      ->FindParameterByName(name);
}

// From src/Rendering/0x008740B0_Graphics_Shader_IsValid.cpp
// FUNCTION: 0x008740B0
bool Graphics::Shader::IsValid() const {
  if (*reinterpret_cast<const bool *>((const char *)this + 0x10) != 0) {
    return false;
  }
  return *reinterpret_cast<const ShaderHolderPointer *>((const char *)this +
                                                        0x18) != 0
             ? true
             : false;
}
