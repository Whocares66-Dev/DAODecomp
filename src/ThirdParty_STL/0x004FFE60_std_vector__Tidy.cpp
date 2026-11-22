#include <vector>

// The verified header supplies its own ABI string declaration.
#define wstring MaterialTextureWString
#include "Graphics/MaterialTextureDeclaration.h"
#undef wstring

// FUNCTION: 0x004FFE60 std::vector<Graphics::MaterialTextureDeclaration>::_Tidy
template void std::vector<Graphics::MaterialTextureDeclaration>::_Tidy();
