// Keep the verified header's std::wstring declaration separate from VC8's typedef.
#define wstring VC8_wstring
#include <vector>
#undef wstring
#include "Graphics/MaterialTextureDeclaration.h"

// FUNCTION: 0x004FF700 std::vector<Graphics::MaterialTextureDeclaration>::_Ucopy
template Graphics::MaterialTextureDeclaration* std::vector<Graphics::MaterialTextureDeclaration>::_Ucopy(Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*, Graphics::MaterialTextureDeclaration*);
