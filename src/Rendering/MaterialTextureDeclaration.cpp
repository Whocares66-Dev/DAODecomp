#include "Graphics/MaterialTextureDeclaration.h"

// From
// src/Rendering/0x004FEA00_Graphics_MaterialTextureDeclaration_MaterialTextureDeclaration.cpp
// FUNCTION: 0x004FEA00
Graphics::MaterialTextureDeclaration::MaterialTextureDeclaration(const MaterialTextureDeclaration &source)
    : parameterNameId(source.parameterNameId), prefix(source.prefix), suffix(source.suffix),
      defaultNameId(source.defaultNameId)
{
}

// The exe folds the default constructor with WStringPair's (0x004F26B0) and the destructor into 0x00491460.
Graphics::MaterialTextureDeclaration::MaterialTextureDeclaration()
{
}

Graphics::MaterialTextureDeclaration::~MaterialTextureDeclaration()
{
}

#include "ECBase/ECDynArray.h"

// The declarations' out-of-range element (MaterialObjectInstance's lookups).
template Graphics::MaterialTextureDeclaration ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::s_default;
