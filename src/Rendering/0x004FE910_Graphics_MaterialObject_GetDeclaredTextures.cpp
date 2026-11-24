#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x004FE910
ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>* Graphics::MaterialObject::GetDeclaredTextures() { return &declaredTextures; }
