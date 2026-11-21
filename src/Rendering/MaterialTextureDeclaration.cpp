#include "../../include/Graphics/MaterialTextureDeclaration.h"

// From src/Rendering/0x004FEA00_Graphics_MaterialTextureDeclaration_MaterialTextureDeclaration.cpp
// FUNCTION: 0x004FEA00
Graphics::MaterialTextureDeclaration::MaterialTextureDeclaration(const MaterialTextureDeclaration& source)
    : parameterNameId(source.parameterNameId),
      prefix(source.prefix),
      suffix(source.suffix),
      defaultNameId(source.defaultNameId) {
}
