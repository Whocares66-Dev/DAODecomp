#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialTextureDeclaration.h"

// The executable calls these VC8 vector members out of line.
template <> std::vector<Graphics::MaterialTextureDeclaration>::~vector();

template <>
std::vector<Graphics::MaterialTextureDeclaration> &std::vector<Graphics::MaterialTextureDeclaration>::operator=(
    const std::vector<Graphics::MaterialTextureDeclaration> &other);

// FUNCTION: 0x00500A30 ECBase::ECDynArray<Graphics::MaterialTextureDeclaration >::operator=
template ECBase::ECDynArray<Graphics::MaterialTextureDeclaration> &ECBase::ECDynArray<
    Graphics::MaterialTextureDeclaration>::operator=(const ECBase::ECDynArray<Graphics::MaterialTextureDeclaration> &);

// FUNCTION: 0x00500BB0 ECBase::ECDynArray<Graphics::MaterialTextureDeclaration >::ECDynArray
template ECBase::ECDynArray<Graphics::MaterialTextureDeclaration>::ECDynArray(unsigned int);
