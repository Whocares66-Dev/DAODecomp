#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"

template<> bool std::vector<Graphics::MaterialTextureDeclaration>::empty() const;  // 0x00648C30, out of line (folded)

// FUNCTION: 0x004F2990
bool Graphics::MaterialObjectInstance::HasTextureParameters()
{
    return !materialObject.Get()->GetDeclaredTextures()->empty();
}
