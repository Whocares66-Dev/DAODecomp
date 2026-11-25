// ECDynArray<Graphics::MaterialTextureDeclaration>::operator= (MaterialObject::Load 0x00502CD0 assigns declaredTextures,
// +0x10C, with it; the vector's assignment 0x00500520 steps by 0x40), the header's template body instantiated here.
#include "Graphics/MaterialTextureDeclaration.h"
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x00500A30 ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::operator=
template ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>& ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::operator=(const ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>&);
